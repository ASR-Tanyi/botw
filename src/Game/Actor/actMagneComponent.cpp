#include "Game/Actor/actMagneComponent.h"
#include <cmath>
#include <gsys/gsysModel.h>
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actSensorUtil.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorSystem.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/ActorSystem/actPlayerLink.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/Effect/eftSystem.h"
#include "KingSystem/Graphics/gfxUkingModelRenderOptionsMgr.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Resource/Actor/resResourceModelList.h"
#include "KingSystem/System/StageInfo.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/MathUtil.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/XLink/xlinkHandles.h"

namespace uking {

using ksys::act::Actor;
using ksys::phys::ContactPointInfo;
using ksys::phys::MotionType;
using ksys::phys::RigidBody;

constexpr s32 cMagnesisUiIndex = 0;

static bool hasContactPoint(ContactPointInfo* info) {
    return info && info->getNumContactPoints() != 0 && info->begin().isValid();
}

MagneComponent::MagneComponent() {
    mFlags.change(Flag::Enabled, true);
}

MagneComponent::~MagneComponent() {
    MagneComponent::cancelMagneGrabIfTarget();
}

void MagneComponent::cancelMagneGrabIfTarget() {
    auto* mgr = MagneMgr::instance();
    if (!mgr)
        return;

    if (mgr->isGrabbedComponent(this))
        endMagneGrab(&mgr->getGrabState(), false);
    else if (mgr->getTargetActorLink().hasProcById(mActor))
        mgr->requestCancelMagneGrab();
}

bool MagneComponent::isMagneGrabbed() {
    if (!mFlags.isOn(Flag::Grabbed))
        return false;
    auto* mgr = MagneMgr::instance();
    return mgr && mgr->isMagneGrabbing();
}

void MagneComponent::setMagneEnabled(bool enabled) {
    if (mFlags.isOn(Flag::Enabled) && !enabled) {
        if (mFlags.isOn(Flag::Metal)) {
            mActor->resetStasisFlag(Actor::StasisFlag(3));
            mFlags.change(Flag::Highlighted, false);
        }
    } else if (!mFlags.isOn(Flag::Enabled) && enabled) {
        if (mFlags.isOn(Flag::Metal))
            mActor->setStasisFlag(Actor::StasisFlag::_1);
    }

    if (enabled)
        mFlags.change(Flag::Enabled, true);
    else
        mFlags.change(Flag::Enabled, false);
}

bool MagneComponent::isMagneEnabled() {
    return mFlags.isOn(Flag::Enabled);
}

bool MagneComponent::isMagneGrabBlockedByContact() {
    if (mFlags.isOn(Flag::BlockedByContact))
        return true;
    return mActor->getActorFlags2().isOn(Actor::ActorFlag2::_40);
}

static bool hasMetalRigidBody(Actor* actor) {
    if (!actor)
        return false;

    auto* body_set = actor->getRigidBody(act::getStr_Tgt().cstr());
    if (!body_set)
        return false;

    const auto& bodies = body_set->getRigidBodies();
    for (s32 i = 0, n = bodies.size(); i < n; ++i) {
        if (isMetalRigidBody(bodies[i]))
            return true;
    }
    return false;
}

void MagneComponent::init(Actor* actor) {
    mActor = actor;

    mFlags.change(Flag::Metal, hasMetalRigidBody(actor));

    if (mFlags.isOn(Flag::Metal)) {
        mActor->setStasisFlag(Actor::StasisFlag::_1);
        updateAwarenessSourceRadius();
    }

    mFlags.change(Flag::CatchSoundPlayed, false);
}

// NON_MATCHING: if there is no awareness source, the original does something with the name of the
// profile that does not have any effect
[[gnu::noinline]] void MagneComponent::updateAwarenessSourceRadius() {
    auto* holder = mActor->getAwarenessSourceHolder();
    if (!holder)
        return;

    auto* source = sead::DynamicCast<ksys::act::AwarenessSource>(holder->getSource());
    if (!source)
        return;

    const auto& aabb = mActor->getAabb();
    source->setRadius((aabb.getMin() - aabb.getMax()).length() * 0.5f);
}

bool MagneComponent::isGrabbedActor(MagneMgr* mgr) const {
    ksys::act::ActorLinkConstDataAccess accessor;
    mgr->acquireGrabbedActor(&accessor);
    return accessor.getId() == mActor->getId();
}

static bool isInMagneForceRadius(Actor* actor) {
    auto* mgr = MagneMgr::instance();
    if (!mgr)
        return false;
    sead::Vector3f pos;
    actor->getMtx().getTranslation(pos);
    return mgr->isInMagneForceRadius(pos);
}

void MagneComponent::updateMagneGrabState() {
    auto* mgr = MagneMgr::instance();
    if (!mgr)
        return;

    bool should_cancel;
    if (mFlags.isOn(Flag::Grabbed)) {
        ksys::act::ActorLinkConstDataAccess accessor;
        mgr->acquireGrabbedActor(&accessor);
        should_cancel = !accessor.hasProc() || accessor.getId() != mActor->getId();
    } else {
        should_cancel = !mFlags.isOn(Flag::GrabStarting) && isGrabbedActor(mgr);
    }

    if (should_cancel) {
        mgr->requestCancelMagneGrab();
        if (mgr->isGrabbedComponent(this))
            endMagneGrab(&mgr->getGrabState(), true);
        mFlags.change(Flag::Grabbed, false);
        return;
    }

    if (mFlags.isOn(Flag::Highlighted) && !ui::isSelectedRuneEqualToItemType(cMagnesisUiIndex)) {
        mActor->resetStasisFlag(Actor::StasisFlag::_2);
        mFlags.change(Flag::Highlighted, false);
    }

    if (ui::isSelectedRuneEqualToItemType(cMagnesisUiIndex) || isMagneGrabbed())
        updateMagneContactFlags();

    const bool enabled = mFlags.isOn(Flag::Enabled);
    const bool grabbed = mFlags.isOn(Flag::Grabbed);
    if (!enabled) {
        if (grabbed && mgr->isGrabbedComponent(this))
            endMagneGrab(&mgr->getGrabState(), true);
        return;
    }

    if (grabbed) {
        if (!mgr->isGrabbedComponent(this))
            return;

        auto* state = &mgr->getGrabState();
        if (isInMagneForceRadius(mActor)) {
            if (!mgr->isMagneGrabCancelRequested())
                mgr->notifyMagneGrabbed();

            if (mgr->isMagneGrabbing()) {
                if (mFlags.isOn(Flag::BlockedByContact)) {
                    mgr->requestCancelMagneGrab();
                } else {
                    applyMagneForceToRigidBody(state);
                    applyMagnesisRotationTowardPlayer(state);
                    if (auto* body = mActor->getMainBody()) {
                        body->setNoCharStandingOn(true);
                        if (body->getMotionType() == MotionType::Keyframed)
                            mgr->setGrabbedBodyKeyframed(true);
                        else
                            mgr->setGrabbedBodyKeyframed(false);
                    }
                }
            }
        } else {
            endMagneGrab(state, true);
        }
    } else if (ui::isSelectedRuneEqualToItemType(cMagnesisUiIndex)) {
        if (isMagneGrabbed() || mgr->isMagneTargetActor(mActor)) {
            mActor->setStasisFlag(Actor::StasisFlag::_2);
            mFlags.change(Flag::Highlighted, true);
        } else {
            mActor->resetStasisFlag(Actor::StasisFlag::_2);
            mFlags.change(Flag::Highlighted, false);
        }
    }

    if (isMagneGrabbed()) {
        const f32 terror = MagneMgr::instance() ? MagneMgr::instance()->getObjectTerror() : 2.0f;
        if (auto* holder = mActor->getAwarenessSourceHolder())
            holder->requestLevel(2, terror, 0x10);
    }
}

void MagneComponent::endMagneGrab(MagneMgr::GrabState* state, bool play_sound) {
    ksys::gfx::UkingModelRenderOptionsMgr::instance()->setSpecialEffectB(mActor->getModel(), 0.0f);
    mActor->resetStasisFlag(Actor::StasisFlag::_2);
    mFlags.change(Flag::Highlighted, false);

    if (auto* physics = mActor->getPhysics()) {
        s32 param_idx = 0;
        for (s32 i = 0, num_sets = physics->getNumRigidBodySets(); i < num_sets; ++i) {
            auto* body_set = physics->getRigidBodySet(i);
            if (!body_set)
                continue;

            for (s32 j = 0, num = body_set->getRigidBodies().size(); j < num; ++j) {
                auto* body = body_set->getRigidBody(j);
                if (!body || body->isSensor())
                    continue;

                auto& param = state->body_params[param_idx];
                ++param_idx;
                body->setGravityFactor(param.gravity_factor);
                body->setFrictionScale(param.friction_scale);
                body->setRestitutionScale(param.restitution_scale);
                body->setNoCharStandingOn(
                    param.flags.isOff(MagneMgr::GrabState::BodyParam::CharStandingAllowed));
                body->x_114(false);
                body->setRequestMgrContactCallbackEnabled(false);
                body->setMotionFlag(RigidBody::MotionFlag::_20000);
            }
        }
    }

    auto* mgr = MagneMgr::instance();
    if (mgr) {
        mgr->setGrabbedBodyKeyframed(false);
        if (mgr->getGrabbedActorLink().hasProcById(mActor))
            mgr->getGrabbedActorLink().reset();
        mgr->requestCancelMagneGrab();
    }

    if (auto* x = mActor->get598())
        x->_10.reset(0x1000);

    killMagneMarkerEffects(state);
    stopMagneCatchSound(state, play_sound);
    mgr->getGrabbedComponent().compareExchange(this, nullptr);
    mFlags.change(Flag::Grabbed, false);
}

// NON_MATCHING: the result of the loop is tested in a different way
void MagneComponent::updateMagneContactFlags() {
    if (!ksys::act::ActorSystem::instance()->getPlayerLink()) {
        mFlags.change(Flag::BlockedByContact, true);
        return;
    }

    bool can_grab = true;
    bool player_standing = false;
    if (auto* body = mActor->getMainBody()) {
        auto* info = body->getContactPointInfo();
        if (!hasContactPoint(info)) {
            mFlags.change(Flag::BlockedByContact, false);
            mFlags.change(Flag::PlayerStandingOnActor, false);
            return;
        }

        const auto* player = ksys::act::ActorSystem::instance()->getPlayerLink();
        const auto* ragdoll = player->getRagdollMaybe();
        if (!ragdoll)
            return;
        const auto* controller = ragdoll->character_controller;
        if (!controller)
            return;

        const bool x = controller->sub_7100F6337C();
        sead::Vector3f player_pos;
        for (auto it = info->begin(), end = info->end(); it != end; ++it) {
            auto* tag =
                sead::DynamicCast<ksys::act::PhysicsUserTag>(it.getPoint()->body_b->getUserTag());
            if (!tag)
                continue;

            ksys::act::ActorLinkConstDataAccess accessor;
            tag->acquireActor(&accessor);

            if (x && ksys::act::isPlayerProfile(accessor) &&
                it.getPoint()->separating_normal.y > 0.1f) {
                const f32 y = it.getPointPosition(ContactPointInfo::Iterator::Point::BodyA).y;
                controller->getPosition(&player_pos);
                if (y < player_pos.y + 0.05f) {
                    can_grab = false;
                    break;
                }
            }

            if (!isCurrentMapDungeon126() &&
                (mActor->get68f() || body->hasConstraintWithUserData())) {
                continue;
            }

            if ((x && it.getPoint()->body_b->getMotionType() == MotionType::Dynamic) ||
                (accessor.hasProc() && accessor.isMagneGrabBlockedByContact())) {
                player_standing = true;
                if (it.getPoint()->separating_normal.y > 0.1f) {
                    const f32 y = it.getPointPosition(ContactPointInfo::Iterator::Point::BodyA).y;
                    controller->getPosition(&player_pos);
                    if (y < player_pos.y - 0.05f) {
                        can_grab = false;
                        break;
                    }
                }
            }
        }
    }

    mFlags.change(Flag::BlockedByContact, !can_grab);
    mFlags.change(Flag::PlayerStandingOnActor, !can_grab || player_standing);
}

static void getGrabbedBox(MagneMgr::GrabbedBox* box, sead::Matrix34f mtx,
                          const sead::BoundBox3f& aabb) {
    mtx.getTranslation(box->center);
    mtx.toQuat(box->rotation);
    box->half_extents.x = aabb.getSizeX() * 0.5f;
    box->half_extents.y = aabb.getSizeY() * 0.5f;
    box->half_extents.z = aabb.getSizeZ() * 0.5f;
}

void MagneComponent::calcMagneGrab() {
    if (!mFlags.isOn(Flag::Enabled) || !isMagneGrabbed())
        return;

    auto* mgr = MagneMgr::instance();
    if (!mgr || !mgr->isGrabbedComponent(this))
        return;

    auto* state = &mgr->getGrabState();
    updateMagneMarkerEffects(state);
    updateMagneCatchSounds(state);

    sead::Vector3f pos;
    getMagneGrabPos(&pos, nullptr);

    if (auto* body = mActor->getMainBody()) {
        sead::BoundBox3f aabb;
        body->getAabbInLocal(&aabb);
        sead::Vector3f center;
        body->getCenterOfMassInWorld(&center);

        sead::Matrix34f mtx = mActor->getMtx();
        mtx.setTranslation(center);
        MagneMgr::GrabbedBox box;
        getGrabbedBox(&box, mtx, aabb);
        mgr->setGrabbedBox(box);
    }

    mgr->setGrabbedTargetPos(pos);
    state->actor_velocity = mActor->getVelocity();
    if (state->fast_sound_timer > 0)
        --state->fast_sound_timer;
}

void MagneComponent::updateMagneConnectEffectMtx() {
    if (!mFlags.isOn(Flag::Enabled) || !isMagneGrabbed())
        return;

    bool is_equipping;
    {
        ksys::act::ActorLinkConstDataAccess player;
        act::PlayerInfo::acquirePlayer(&player);
        is_equipping = act::PlayerBase::isPlayingItemEquipOrBombReadyAS(player);
    }
    if (is_equipping)
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    MagneMgr::instance()->acquireMagneForceActor(&accessor);
    if (!accessor.hasProc())
        return;

    sead::Vector3f target{0, 0, 0};
    getMagneGrabPos(&target, nullptr);

    sead::Vector3f up;
    accessor.getActorMtx().getBase(up, 1);
    up.normalize();
    const sead::Vector3f pos = up * 0.5f + accessor.getActorMtx().getTranslation();

    sead::Vector3f dir = target - pos;
    const f32 length = dir.length();
    dir.normalize();

    sead::Matrix34f mtx;
    sead::Vector3f front;
    accessor.getActorMtx().getBase(front, 2);
    ksys::util::makeMtxFromFrontAndUp(&mtx, dir, front, pos, false);
    MagneMgr::instance()->setMagneConnectEffectMtx(mtx, length);

    ksys::eft::System::instance()->_192cc = dir;
    ksys::eft::System::instance()->_192d8 = up;
    if (accessor.getXLink()) {
        const f32 angle = std::acos(
            ksys::eft::System::instance()->_192cc.dot(ksys::eft::System::instance()->_192d8));
        if (auto* xlink = accessor.getXLink())
            xlink->setProperty(4, angle * 360.0f / sead::Mathf::pi2(), false);
    }
}

void MagneComponent::startMagneGrab() {
    setUpGrabbedTarget();
}

void MagneComponent::setUpGrabbedTarget() {
    using Side = MagneMgr::GrabState::Side;

    mFlags.change(Flag::GrabStarting, true);
    if (mFlags.isOn(Flag::Grabbed))
        return;

    auto* mgr = MagneMgr::instance();
    if (!mgr)
        return;

    auto* main_body = mActor->getMainBody();
    if (!main_body)
        return;

    if (!mgr->getGrabbedComponent().compareExchange(nullptr, this))
        return;
    if (!mgr->isGrabbedComponent(this))
        return;

    auto* state = &mgr->getGrabState();
    state->follow_ratio = 1.0f;
    state->follow_ratio_receiver.reset();

    mFlags.change(Flag::DirXOnly, ksys::act::hasTag(mActor, ksys::act::tags::MagneDirXOnly));
    mFlags.change(Flag::DirZOnly, ksys::act::hasTag(mActor, ksys::act::tags::MagneDirZOnly));
    mFlags.change(Flag::DirYFree, ksys::act::hasTag(mActor, ksys::act::tags::MagneDirYFree));

    ksys::gfx::UkingModelRenderOptionsMgr::instance()->setSpecialEffectB(mActor->getModel(), 1.0f);

    sead::Vector3f pos;
    getMagneGrabPos(&pos, nullptr);

    sead::BoundBox3f aabb;
    main_body->getAabbInLocal(&aabb);
    MagneMgr::GrabbedBox box;
    getGrabbedBox(&box, mActor->getMtx(), aabb);
    mgr->setGrabbedBox(box);
    mgr->setGrabbedTargetPos(pos);
    mgr->getGrabbedActorLink().acquire(mActor, false);

    if (auto* physics = mActor->getPhysics()) {
        s32 param_idx = 0;
        for (s32 i = 0, num_sets = physics->getNumRigidBodySets(); i < num_sets; ++i) {
            auto* body_set = physics->getRigidBodySet(i);
            if (!body_set)
                continue;

            for (s32 j = 0, num = body_set->getRigidBodies().size(); j < num; ++j) {
                auto* body = body_set->getRigidBody(j);
                if (!body || body->isSensor())
                    continue;

                auto& param = state->body_params[param_idx];
                ++param_idx;
                param.gravity_factor = body->getGravityFactor();
                param.friction_scale = body->getFrictionScale();
                param.restitution_scale = body->getRestitutionScale();
                param.flags.change(MagneMgr::GrabState::BodyParam::CharStandingAllowed,
                                   !body->hasFlag(RigidBody::Flag::NoCharStandingOn));
                body->setGravityFactor(0.0f);
                body->setFrictionScale(0.2f);
                body->setRestitutionScale(0.0f);
                body->x_114(true);
                body->setRequestMgrContactCallbackEnabled(false);
            }
        }
    }

    if (auto* x = mActor->get598())
        x->_10.set(0x1000);

    const sead::Vector3f player_pos = act::getPlayerPosition();
    sead::Vector3f dir = mActor->getMtx().getTranslation() - player_pos;
    dir.y = 0;
    dir.normalize();
    const sead::Matrix34f mtx = mActor->getMtx();
    sead::Vector3f side;
    mtx.getBase(side, 0);
    sead::Vector3f front;
    mtx.getBase(front, 2);
    side.y = 0;
    side.normalize();
    front.y = 0;
    front.normalize();

    f32 max_dot = -1.0f;
    if (!mFlags.isOn(Flag::DirXOnly)) {
        const f32 dot = dir.dot(front);
        if (dot > max_dot) {
            max_dot = dot;
            state->side = Side::Back;
        }
        if (-dot > max_dot) {
            max_dot = -dot;
            state->side = Side::Front;
        }
    }
    if (!mFlags.isOn(Flag::DirZOnly)) {
        const f32 dot = dir.dot(side);
        if (dot > max_dot) {
            max_dot = dot;
            state->side = Side::Left;
        }
        if (-dot > max_dot)
            state->side = Side::Right;
    }

    state->linear_velocity.set(0, 0, 0);
    state->force_ratio = 0;
    act::initActorRotationMatrix(&state->rotation, mActor);
    state->actor_velocity = mActor->getVelocity();
    state->fast_sound_timer = 0;

    mFlags.change(Flag::Grabbed, true);
    mFlags.change(Flag::GrabStarting, false);
}

void MagneComponent::requestCancelMagneGrab() {
    if (!isMagneGrabbed())
        return;

    MagneMgr::instance()->requestCancelMagneGrab();
    if (auto* body = mActor->getMainBody())
        body->setMotionFlag(RigidBody::MotionFlag::_20000);
}

void MagneComponent::cancelMagneGrabIfTarget0() {
    MagneComponent::cancelMagneGrabIfTarget();
}

void MagneComponent::cancelMagneGrabIfTarget1() {
    MagneComponent::cancelMagneGrabIfTarget();
}

bool MagneComponent::isMetal() {
    return mFlags.isOn(Flag::Metal);
}

void MagneComponent::getMagneGrabPos(sead::Vector3f* pos, bool* is_center) {
    if (mActor->getParam() && mActor->getParam()->getRes().mModelList) {
        ksys::act::InfoData::Locator locator;
        if (mActor->getParam()->getRes().mModelList->getLocatorInfo(
                &locator, ksys::act::InfoData::Locator::Type::MagnePos)) {
            if (auto* model = mActor->getModel()) {
                sead::Vector3f offset{locator.pos.x * model->getScale().x,
                                      locator.pos.y * model->getScale().y,
                                      locator.pos.z * model->getScale().z};
                offset.setRotated(model->getMatrix(), offset);
                model->getMatrix().getTranslation(*pos);
                *pos += offset;
                if (is_center)
                    *is_center = false;
                return;
            }
        }
    }

    mActor->x_18(pos);
    if (is_center)
        *is_center = true;
}

static void chaseForceRatio(MagneMgr::GrabState* state, f32 target) {
    sead::Mathf::chase(&state->force_ratio, target, ksys::VFR::instance()->getDeltaFrame() * 0.1f);
}

// NON_MATCHING: regalloc (swapped operands)
void MagneComponent::applyMagneForceToRigidBody(MagneMgr::GrabState* state) {
    auto* body = mActor->getMainBody();
    if (!body)
        return;

    MagneMgr::ForceParam param;
    MagneMgr::instance()->getMagneForceDampAndVelRate(&param);

    sead::Vector3f velocity;
    sead::Vector3f grab_pos;
    bool is_center = true;
    getMagneGrabPos(&grab_pos, &is_center);
    body->getLinearVelocity(&velocity);

    const sead::Vector3f target_pos = MagneMgr::instance()->getMagneForcePos();
    const sead::Vector3f current_pos = grab_pos;
    const f32 follow_ratio = state->follow_ratio;
    const f32 damp = param.damp;
    const f32 velocity_rate = param.velocity_rate;
    const sead::Vector3f current_velocity = velocity;

    sead::Vector3f old_dir = state->linear_velocity;
    sead::Vector3f pull = target_pos - current_pos;
    const f32 old_speed = old_dir.normalize();
    pull *= velocity_rate;
    const f32 dot = old_dir.dot(velocity);

    const bool has_constraint = body->hasConstraintWithUserData();
    if (!has_constraint && state->linear_velocity.y - velocity.y > 0.5f) {
        chaseForceRatio(state, 1.0f);
        mFlags.change(Flag::Falling, true);
        mFlags.change(Flag::_20, false);
    } else if (!(dot >= old_speed * -10.0f)) {
        chaseForceRatio(state, 0.0f);
        mFlags.change(Flag::Falling, false);
        mFlags.change(Flag::_20, false);
    } else {
        chaseForceRatio(state, 1.0f);
        mFlags.change(Flag::Falling, false);
        mFlags.change(Flag::_20, true);
    }

    pull *= follow_ratio;
    sead::Vector3f force = pull - damp * current_velocity;
    f32 force_ratio = state->force_ratio;
    f32 speed = velocity.normalize();
    const f32 max_speed = mActor->get720() > 0 ? 6.5f : 25.0f;
    if (max_speed < speed)
        speed = max_speed;
    force_ratio = sead::Mathf::clampMin(force_ratio, 0.1f);
    velocity *= force_ratio * speed;
    body->setLinearVelocity(velocity);

    f32 mass = body->getMass();
    if (sead::Mathf::abs(mass) > sead::Mathf::maxNumber())
        mass = 10000.0f;

    const f32 force_y = force.y;
    force.y = 0;
    const f32 force_xz = sead::Mathf::clamp(force.normalize(), -4.0f, 4.0f);
    force *= force_ratio * force_xz;
    force.y = force_y;
    force *= has_constraint ? 2.0f : 1.0f;

    if (is_center)
        body->applyLinearImpulse(mass * force);
    else
        body->applyPointImpulse(mass * force, grab_pos);

    body->getLinearVelocity(&state->linear_velocity);
    // XXX: the result is not used.
    mFlags.getDirect();
}

// NON_MATCHING: regalloc, and the unused result of hasContactPoint is not optimised out completely
void MagneComponent::applyMagnesisRotationTowardPlayer(MagneMgr::GrabState* state) {
    using Side = MagneMgr::GrabState::Side;

    if (mActor->get720() > 0)
        return;

    auto* body = mActor->getMainBody();
    if (!body)
        return;

    const auto motion_type = body->getMotionType();
    if (ksys::act::hasTag(mActor, ksys::act::tags::MagneNoDirControl))
        return;
    if (motion_type == MotionType::Fixed || motion_type == MotionType::Keyframed)
        return;
    if (body->x_103(1))
        return;

    sead::Vector3f ang_velocity;
    body->getAngularVelocity(&ang_velocity);
    sead::Vector3f new_velocity;
    sead::Vector3f velocity;
    body->getLinearVelocity(&velocity);

    const sead::Vector3f player_pos = act::getPlayerPosition();
    sead::Vector3f dir = player_pos - mActor->getMtx().getTranslation();
    dir.y = 0;
    dir.normalize();
    const sead::Matrix34f actor_mtx = mActor->getMtx();
    sead::Vector3f actor_side;
    actor_mtx.getBase(actor_side, 0);
    sead::Vector3f actor_up;
    actor_mtx.getBase(actor_up, 1);
    sead::Vector3f actor_front;
    actor_mtx.getBase(actor_front, 2);
    actor_side.y = 0;
    actor_side.normalize();
    actor_front.y = 0;
    actor_front.normalize();

    f32 max_dot = -1.0f;
    if (!mFlags.isOn(Flag::DirXOnly)) {
        const f32 dot = dir.dot(actor_front);
        if (-dot > max_dot) {
            max_dot = -dot;
            state->side = Side::Back;
        }
        if (dot > max_dot) {
            max_dot = dot;
            state->side = Side::Front;
        }
    }
    if (!mFlags.isOn(Flag::DirZOnly)) {
        const f32 dot = dir.dot(actor_side);
        if (-dot > max_dot) {
            max_dot = -dot;
            state->side = Side::Left;
        }
        if (dot > max_dot)
            state->side = Side::Right;
    }

    sead::Vector3f front;
    switch (state->side) {
    case Side::Back:
        front.set(-dir.x, 0, -dir.z);
        break;
    case Side::Left:
        front.set(dir.z, 0, -dir.x);
        break;
    case Side::Right:
        front.set(-dir.z, 0, dir.x);
        break;
    case Side::Front:
        front.set(dir.x, 0, dir.z);
        break;
    }

    sead::Vector3f side{front.z, 0, -front.x};
    sead::Vector3f up = sead::Vector3f::ey;
    if (mFlags.isOn(Flag::DirYFree) && actor_up.dot(sead::Vector3f::ey) < 0) {
        up = -up;
        switch (state->side) {
        case Side::Back:
            side = -side;
            break;
        case Side::Front:
            side = -side;
            break;
        case Side::Left:
            front = -front;
            break;
        case Side::Right:
            front = -front;
            break;
        }
    }

    sead::Matrix34f mtx;
    mtx.setBase(0, side);
    mtx.setBase(1, up);
    mtx.setBase(2, front);
    mtx.setTranslation(body->getPosition());

    body->computeAngularVelocity(&new_velocity, mtx);
    sead::Vector3f diff = new_velocity - ang_velocity;

    if (!mFlags.isOn(Flag::Falling)) {
        // Make the object swing when it moves.
        const sead::Vector3f dir_side{dir.z, 0, -dir.x};
        diff -= dir_side * velocity.y * 0.35f;
        diff += sead::Vector3f::ey * velocity.dot(dir_side) * 0.35f;
    }

    const f32 rate = state->force_ratio * 0.13f + 0.02f;
    new_velocity = ang_velocity + rate * (diff * ksys::VFR::instance()->getDeltaFrame());
    const f32 speed = sead::Mathf::clamp(new_velocity.normalize(), -2.0f, 2.0f);
    new_velocity = new_velocity * speed;
    body->setAngularVelocity(new_velocity);
    // XXX: the result is not used.
    hasContactPoint(body->getContactPointInfo());
    body->setGravityFactor(0.0f);
}

bool MagneComponent::isCurrentMapDungeon126() {
    return ksys::StageInfo::getCurrentMapType() == "CDungeon" &&
           ksys::StageInfo::getCurrentMapName() == "Dungeon126";
}

void MagneComponent::killMagneMarkerEffects(MagneMgr::GrabState* state) {
    ksys::xlink::killHandle(state->marker_ground_handle);
    ksys::xlink::killHandle(state->marker_line_1_handle);
    ksys::xlink::killHandle(state->marker_line_2_handle);
}

bool MagneComponent::handleActorMessage(const ksys::Message* message) {
    if (message->getType() == ksys::MessageType(0x80000b4)) {
        if (auto* mgr = MagneMgr::instance()) {
            if (!mgr->isGrabbedComponent(this))
                return false;
            endMagneGrab(&mgr->getGrabState(), true);
            return true;
        }
    }

    if (!isMagneGrabbed())
        return false;

    auto* mgr = MagneMgr::instance();
    if (!mgr || !mgr->isGrabbedComponent(this))
        return false;

    auto& state = mgr->getGrabState();
    if (state.follow_ratio_receiver.receive(*message)) {
        setFollowRatio(state.follow_ratio_receiver.mRatio);
        state.follow_ratio_receiver.reset();
    }
    return false;
}

bool MagneComponent::isPlayerStandingOnActorMaybe() {
    return mFlags.isOn(Flag::PlayerStandingOnActor);
}

}  // namespace uking
