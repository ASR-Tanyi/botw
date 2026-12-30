#include "Game/Actor/actRagdollHelper.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actBoneControlUtil.h"
#include "Game/Actor/actSensorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorBoneControl.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/Ragdoll/physRagdollImpulseHelper.h"
#include "KingSystem/Physics/Ragdoll/physRagdollInstance.h"
#include "KingSystem/Physics/Ragdoll/physRagdollRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectEnemyRace.h"
#include "KingSystem/System/Timer.h"

namespace uking::act {

using ksys::phys::ContactLayer;

static const char* sImpulseInfoNames[] = {
    "Sword",     "LargeSword", "Spear",   "Arrow",   "Bomb",    "Default", "Default",
    "ShockWave", "Default",    "Default", "Default", "Default", "Gust",
};

bool RagdollHelper::init(sead::Heap* heap) {
    auto* ragdoll = mActor->getRagdollInstance();
    if (!ragdoll)
        return true;

    ragdoll->setGravityFactor(1.25f);
    mImpulseHelper = new (heap) ksys::phys::RagdollImpulseHelper;
    if (!mImpulseHelper)
        return false;
    return mImpulseHelper->init(mActor, ragdoll, heap);
}

void RagdollHelper::finalize() {
    auto* ragdoll = mActor->getRagdollInstance();
    if (ragdoll && ragdoll->isAddedToWorld()) {
        ragdoll->removeFromWorldImmediately();
        return;
    }

    if (mImpulseHelper) {
        mImpulseHelper->finalize();
        delete mImpulseHelper;
        mImpulseHelper = nullptr;
    }
}

void RagdollHelper::setArmBodiesNoHit(bool no_hit) {
    auto& bodies = mActor->getPhysics()->getRagdollInstance()->getRigidBodies_();
    for (s32 i = 0; i < bodies.size(); ++i) {
        auto* body = bodies[i];
        if (!body)
            continue;

        const auto name = body->getHkBodyName();
        if (name.startsWith("Ragdoll_Arm") || name.startsWith("Ragdoll_Wrist")) {
            if (no_hit)
                body->setContactLayer(ContactLayer::EntityNoHit);
            else
                body->setContactLayer(ContactLayer::EntityRagdoll);
        }
    }
}

static ksys::phys::RigidBody* getFirstBody(ksys::phys::InstanceSet* physics, const char* set_name) {
    if (!physics)
        return nullptr;
    auto* bodies = physics->findRigidBodySet(set_name);
    if (!bodies || bodies->getRigidBodies().size() < 1)
        return nullptr;
    return bodies->getRigidBodies().unsafeAt(0);
}

void RagdollHelper::setupBodies() {
    mFlags.makeAllZero();

    auto* physics = mActor->getPhysics();
    if (!physics)
        return;

    if (mImpulseHelper) {
        auto* bodies = physics->findRigidBodySet(getStr_Tgt());
        if (!bodies || bodies->getRigidBodies().size() < 1)
            return;
        mImpulseHelper->setContactPointInfo(
            bodies->getRigidBodies().unsafeAt(0)->getContactPointInfo());
    }

    if (auto* ragdoll = mActor->getRagdollInstance()) {
        mActor->sub_71011D7E68();

        if (auto* body = getFirstBody(mActor->getPhysics(), "Ragdoll")) {
            sead::Vector3f pos;
            mActor->getMtx().getTranslation(pos);
            sead::BoundBox3f aabb;
            body->getAabbInLocal(&aabb);
            const f32 min_y = aabb.getMin().y;
            pos.y += min_y < 0.0f ? 0.1f - min_y : 0.1f;
            body->setPosition(pos);
            body->addToWorld();
            physics->sub_7100FBD94C(body, true);
            body->setGravityFactor(0.0f);
            body->changeMotionType(ksys::phys::MotionType::Dynamic);
            body->updateCollidableQualityType(true);
            ragdoll->setE0(body);
            ragdoll->disableContactLayer(ContactLayer::EntityRagdoll);
        }

        if (auto* controller = mActor->getCharacterController())
            controller->sub_7100F5EEE0(1.0f);
    }

    mPartialIdx = physics->sub_7100FBDA2C("head_dynamic");
    _d0 = false;
    _d1 = false;
    mBlendTimer = 0;
    mCurrentPartialIdx = -1;
}

static const char* getImpulseInfoName(const RagdollDamageInfo* info) {
    if (info->is_head_shot)
        return "HeadShot";
    if (info->is_silent_kill)
        return "SilentKill";
    if (u32(info->attack_type) < u32(std::size(sImpulseInfoNames)))
        return sImpulseInfoNames[info->attack_type];
    return "Default";
}

static s32 getImpulseLevel(const RagdollDamageInfo* info) {
    if (info->use_max_level)
        return 3;
    if (info->power > 4)
        return 3;
    if (info->power > 2)
        return 2;
    if (info->power == 2)
        return 1;
    return 0;
}

static f32 getRagdollRecoverTime(s32 level, ksys::act::Actor* actor) {
    const auto* race = actor->getParam()->getRes().mGParamList->getEnemyRace();
    switch (level) {
    case 1:
    case 2:
    case 3:
        return race->getSmallLargeRagdollRecoverTime();
    default:
        return race->getSmallRagdollRecoverTime();
    }
}

static f32 getRagdollTime(s32 level, ksys::act::Actor* actor) {
    const auto* race = actor->getParam()->getRes().mGParamList->getEnemyRace();
    switch (level) {
    case 1:
    case 2:
    case 3:
        return race->getSmallLargeRagdollTime();
    default:
        return race->getSmallRagdollTime();
    }
}

void RagdollHelper::startBlowFromDamage(const RagdollDamageInfo* info) {
    if (!mImpulseHelper)
        return;

    startFull();

    ksys::phys::RagdollImpulseHelper::Arg arg;
    arg.name.copy(getImpulseInfoName(info));
    arg.level = getImpulseLevel(info);
    const bool is_in_air = info->is_in_air;
    const s32 dir = info->dir_type != 0 ? -1 : 0;
    arg.part_idx = is_in_air ? 1 : dir;
    arg.actor_mtx = mActor->getMtx();
    arg.source_mtx = info->source_mtx;
    arg.impulse = info->impulse;
    arg.pos = info->pos;
    arg._dc = info->_5f;
    arg.is_blow = true;
    arg.blow_scale = info->_58;
    arg.use_impulse = info->_5c;
    mImpulseHelper->start(&arg);

    mActor->getPhysics()->getRagdollInstance()->x_22(-1, 0.0f);
    _d0 = true;
    pauseActorBoneControl(mActor, true);
    if (auto* bone_control = mActor->getBoneControl())
        bone_control->pauseAndReset(true);
    mCurrentPartialIdx = -1;
    mVibrateCheck.reset();
    _d1 = true;
}

void RagdollHelper::startFull() {
    auto* physics = mActor->getPhysics();
    if (!physics)
        return;

    auto* ragdoll = physics->getRagdollInstance();
    if (!ragdoll)
        return;

    if (!mActor->sub_71011CEA90())
        mActor->sub_71011D7E24();

    if (mFlags.isOn(Flag::ArmBodiesNoHit))
        setArmBodiesNoHit(false);

    physics->changeRagdollControllerMaybe(1);
    ragdoll->x_22(-1, 0.0f);
    ragdoll->disableContactLayer(ContactLayer::EntityRagdoll);
    mBlendState = BlendState::Active;

    if (auto* controller = mActor->getCharacterController())
        controller->sub_7100F5EEE0(0.0f);

    if (mFlags.isOff(Flag::FrozenPlayerContact))
        mActor->getRagdollInstance()->disableContactLayer(ContactLayer::EntityPlayer);
    mFlags.reset(Flag::PartialPlayerContact);
    mCurrentPartialIdx = -1;
}

void RagdollHelper::startPartialFromDamage(const RagdollDamageInfo* info) {
    if (mPartialIdx < 0 || _d0 || isFullyActive() || !mImpulseHelper)
        return;

    mActor->sub_71011D7E24();

    ksys::phys::RagdollImpulseHelper::Arg arg;
    arg.name.copy(getImpulseInfoName(info));
    mImpulseLevel = getImpulseLevel(info);
    arg.level = mImpulseLevel;
    arg.part_idx = -1;
    arg.actor_mtx = mActor->getMtx();
    arg.source_mtx = info->source_mtx;
    arg.impulse = info->impulse;
    arg.pos = info->pos;
    arg._dc = info->_5f;
    arg.is_blow = false;
    arg.use_impulse = info->_5c;
    mImpulseHelper->start(&arg);

    if (mPartialIdx >= 0) {
        mCurrentPartialIdx = mPartialIdx;
        mActor->getPhysics()->changeRagdollControllerMaybe(mPartialIdx);
    }

    mBlendFrames = getRagdollRecoverTime(mImpulseLevel, mActor) * 0.5f;
    mBlendTimer = getRagdollTime(mImpulseLevel, mActor);
    mBlendState = BlendState::Active;

    auto* ragdoll = mActor->getPhysics()->getRagdollInstance();
    ragdoll->x_22(-1, 0.0f);
    ragdoll->enableContactLayer(ContactLayer::EntityRagdoll);
    if (mFlags.isOn(Flag::ArmBodiesNoHit))
        setArmBodiesNoHit(true);

    if (!isFullyActive() && mFlags.isOff(Flag::PartialPlayerContact)) {
        mActor->getRagdollInstance()->enableContactLayer(ContactLayer::EntityPlayer);
        mFlags.set(Flag::PartialPlayerContact);
    }

    pauseActorBoneControl(mActor, false);
    _d1 = true;
}

inline bool RagdollHelper::isPartialRagdoll() const {
    if (mPartialIdx < 0)
        return false;
    const s32 idx = mActor->getPhysics()->get112();
    return idx == mPartialIdx || mPartialIdx == mCurrentPartialIdx || idx == mCurrentPartialIdx;
}

bool RagdollHelper::isFullyActive() const {
    return mActor->sub_71011CEA90() && !isPartialRagdoll();
}

bool RagdollHelper::removeFromWorldAndResetLinks() {
    auto* ragdoll = mActor->getRagdollInstance();
    return !ragdoll || ragdoll->removeFromWorldAndResetLinks();
}

inline f32 RagdollHelper::calcBlendRate() const {
    const f32 frames = mBlendFrames;
    return sead::Mathf::clamp((frames - mBlendTimer) / frames, 0.0f, 1.0f);
}

void RagdollHelper::calcBlend() {
    if (!mActor->getRagdollInstance())
        return;

    _d1 = false;

    if (isPartialRagdoll()) {
        switch (mBlendState) {
        case BlendState::Active:
            ksys::Timer::update(&mBlendTimer, -1.0f);
            if (mBlendTimer <= 0) {
                resumeBoneControl(mActor);
                if (auto* bone_control = mActor->getBoneControl())
                    bone_control->resume();
                mBlendTimer = mBlendFrames;
                mBlendState = BlendState::BlendOut;
            }
            break;
        case BlendState::BlendOut: {
            ksys::Timer::update(&mBlendTimer, -1.0f);
            const f32 rate = calcBlendRate();
            auto* physics = mActor->getPhysics();
            physics->setRagdollFactor(physics->get112(), rate);
            if (mBlendTimer <= 0) {
                mBlendTimer = mBlendFrames;
                mBlendState = BlendState::BlendIn;
            }
            break;
        }
        case BlendState::BlendIn: {
            ksys::Timer::update(&mBlendTimer, -1.0f);
            const f32 rate = calcBlendRate();
            mActor->getRagdollInstance()->x_22(-1, rate);
            if (mBlendTimer <= 0) {
                end();
                mBlendState = BlendState::End;
            }
            break;
        }
        default:
            break;
        }
    } else if (mBlendState == BlendState::BlendOut) {
        ksys::Timer::update(&mBlendTimer, -1.0f);
        const f32 rate = calcBlendRate();
        mActor->getRagdollInstance()->x_22(-1, rate);
        if (mBlendTimer <= 0) {
            end();
            mBlendState = BlendState::BlendIn;
        }
    }

    _d0 = false;
    if (mImpulseHelper)
        mImpulseHelper->setStarted(false);
}

void RagdollHelper::end() {
    if (!mImpulseHelper)
        return;

    if (auto* controller = mActor->getCharacterController())
        controller->sub_7100F5EEE0(1.0f);

    mActor->sub_71011D7E68();
    if (auto* bone_control = mActor->getBoneControl())
        bone_control->resume();

    mActor->getRagdollInstance()->x_22(-1, 1.0f);
    mActor->getRagdollInstance()->disableContactLayer(ContactLayer::EntityRagdoll);
    if (mFlags.isOff(Flag::FrozenPlayerContact))
        mActor->getRagdollInstance()->disableContactLayer(ContactLayer::EntityPlayer);
    mFlags.reset(Flag::PartialPlayerContact);
    mBlendState = BlendState::BlendIn;
}

void RagdollHelper::start() {
    if (!mActor->sub_71011CEA90())
        return;

    auto* actor = mActor;
    if (mPartialIdx >= 0) {
        const s32 idx = actor->getPhysics()->get112();
        if (idx == mPartialIdx || idx == mCurrentPartialIdx || mPartialIdx == mCurrentPartialIdx)
            return;
    }

    if (auto* controller = actor->getCharacterController())
        controller->sub_7100F5EEE0(1.0f);
    mBlendState = BlendState::BlendOut;
    mBlendFrames = 5;
    mBlendTimer = 5;
}

bool RagdollHelper::isFullyActiveWithImpulseHelper() const {
    if (!mImpulseHelper || !mActor->sub_71011CEA90())
        return false;
    return isFullyActive();
}

void RagdollHelper::getBoneMtxAlignedToGround(sead::Matrix34f* mtx,
                                              const sead::SafeString& bone_name) const {
    const s32 idx = mActor->getRagdollInstance()->getBoneIndexByName(bone_name);
    if (idx < 0)
        return;

    sead::Vector3f hit_pos;
    sead::Vector3f normal = sead::Vector3f::ey;
    sead::Matrix34f body_mtx;
    mActor->getRagdollInstance()->getRigidBodies_()[idx]->getTransform(&body_mtx);

    sead::Vector3f from;
    body_mtx.getTranslation(from);
    sead::Vector3f to = from;
    to.y -= 15.0f;
    if (!rayCastGround(from, to, 0.0f, &hit_pos, &normal, nullptr))
        normal = sead::Vector3f::ey;

    getBoneMtx(mtx, idx, normal);
}

inline bool RagdollHelper::getBoneMtx(sead::Matrix34f* mtx, s32 bone_idx,
                                      const sead::Vector3f& y_axis) const {
    auto* ragdoll = mActor->getRagdollInstance();
    if (!ragdoll || !ragdoll->getRigidBodies_()[bone_idx])
        return false;
    *mtx = ragdoll->getTransformWithCustomYAxis(bone_idx, y_axis);
    return true;
}

bool RagdollHelper::hasContactPoints() const {
    if (!mImpulseHelper)
        return false;
    auto* physics = mActor->getPhysics();
    return physics && physics->hasRagdollContactPointInfo();
}

void RagdollHelper::enableFrozenPlayerContact() {
    if (mFlags.isOn(Flag::FrozenPlayerContact))
        return;

    mActor->getPhysics()->sub_7100FBDD40(true);
    if (mActor->getRagdollInstance())
        mActor->getRagdollInstance()->enableContactLayer(ContactLayer::EntityPlayer);
    mFlags.set(Flag::FrozenPlayerContact);
}

void RagdollHelper::disableFrozenPlayerContact() {
    if (mFlags.isOff(Flag::FrozenPlayerContact))
        return;

    mActor->getPhysics()->sub_7100FBDD40(false);
    if (mFlags.isOff(Flag::PartialPlayerContact) && mActor->getRagdollInstance())
        mActor->getRagdollInstance()->disableContactLayer(ContactLayer::EntityPlayer);
    mFlags.reset(Flag::FrozenPlayerContact);
}

bool RagdollHelper::getBoneMtxWithCustomYAxis(sead::Matrix34f* mtx,
                                              const gsys::BoneAccessKey& bone_key,
                                              const sead::Vector3f& y_axis) const {
    auto* ragdoll = mActor->getRagdollInstance();
    if (!ragdoll)
        return false;

    const s32 idx = ragdoll->getBoneIndexByModelKey(bone_key);
    if (idx < 0 || !ragdoll->getRigidBodies_()[idx])
        return false;

    *mtx = ragdoll->getTransformWithCustomYAxis(idx, y_axis);
    return true;
}

void RagdollHelper::getImpulseValuesMaybe(sead::Vector3f* values) const {
    *values = mImpulseHelper->getImpulseDir();
}

f32 RagdollHelper::getImpulseTimeSecMaybe() const {
    return mImpulseHelper->getSpeed() / 30.0f;
}

bool RagdollHelper::isAtRest() const {
    auto* ragdoll = mActor->getRagdollInstance();
    if (!ragdoll)
        return true;
    if (_d1)
        return false;
    return ragdoll->sub_7101221D24();
}

bool RagdollHelper::isMovingWithTimerExpiredMaybe() const {
    auto* ragdoll = mActor->getRagdollInstance();
    if (!ragdoll)
        return false;
    if (_d1)
        return false;
    if (ragdoll->sub_7101221D24())
        return false;
    return mVibrateCheck.hasStuckTimerEnded();
}

void RagdollHelper::updateVibrateCheckRefPos(const sead::SafeString& bone_name) {
    const s32 idx = mActor->getRagdollInstance()->getBoneIndexByName(bone_name);
    if (idx < 0)
        return;

    sead::Vector3f pos;
    if (auto* ragdoll = mActor->getRagdollInstance()) {
        if (auto* body = ragdoll->getRigidBodies_()[idx])
            body->getPosition(&pos);
    }
    mVibrateCheck.update(pos);
}

bool RagdollHelper::sub_71006EE274() const {
    return mImpulseHelper->isStarted();
}

void RagdollHelper::updateDamageIdx(const sead::SafeString& name) {
    if (auto* physics = mActor->getPhysics())
        mPartialIdx = physics->sub_7100FBDA2C(name);
}

void RagdollHelper::setFrictionScaleMaybe(f32 scale) {
    if (auto* physics = mActor->getPhysics())
        physics->setRagdollFrictionScale(scale);
}

void RagdollHelper::resetFrictionScaleMaybe() {
    setFrictionScaleMaybe(1.0f);
}

}  // namespace uking::act
