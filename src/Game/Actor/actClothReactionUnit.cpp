#include "Game/Actor/actClothReactionUnit.h"
#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>
#include "Game/Actor/Damage/actDamageMgr.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorContactCollector.h"
#include "Game/Actor/actSensorUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physContactMgr.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectClothReaction.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::act {

// NON_MATCHING: one store has a different position in the ClothReactionWall version
template <typename T>
T* makeSubUnit(sead::Heap* heap, ksys::act::Actor* actor, const typename T::Arg& arg) {
    auto* unit = new (heap) T();
    if (unit && !unit->init(actor, arg)) {
        delete unit;
        unit = nullptr;
    }
    return unit;
}

static void calcSubUnit(ClothReactionSubUnit* unit) {
    if (unit && unit->isActive() && !unit->isBodyInactive())
        unit->calc();
}

void ClothReactionBoneUnit::resetBone() {
    bind();
}

void ClothReactionBoneUnit::unbindBoneHandle() {
    unbind();
}

// NON_MATCHING: the stack offset of the bone key is different
void ClothReactionSurfaceUnit::updateBone(f32 offset, const sead::Vector3f& pos,
                                          const sead::Vector3f& normal) {
    sead::Vector3f translation;
    translation.set(pos);
    translation.x -= normal.x * offset;
    translation.y -= normal.y * offset;
    translation.z -= normal.z * offset;

    const sead::Matrix34f handle_mtx = mBoneHandle.getMtx();
    sead::Matrix34f mtx;
    mtx.setMul(mActor->getMtx(), handle_mtx);
    sead::Vector3f front;
    mtx.getBase(front, 2);
    front.normalize();

    sead::Vector3f cross;
    cross.setCross(normal, front);
    if (cross.squaredLength() == 0) {
        cross.setCross(normal, sead::Vector3f::ey);
        if (cross.squaredLength() == 0)
            front = sead::Vector3f::ez;
        else
            front = sead::Vector3f::ey;
    }

    ksys::util::makeMtxFromFrontAndUpMaybe(&mtx, front, normal, translation, false);

    sead::Matrix34f inverse;
    inverse.setInverse(mActor->getMtx());
    sead::Matrix34f local_mtx;
    local_mtx.setMul(inverse, mtx);

    sead::Vector3f target;
    local_mtx.getTranslation(target);
    const f32 step = mMoveSpeed * ksys::VFR::instance()->getDeltaFrame();
    sead::Vector3f diff = target - mLocalPos;
    const f32 distance = diff.length();
    if (distance <= step) {
        mLocalPos = target;
    } else {
        diff *= 1.0f / distance;
        mLocalPos.setScaleAdd(step, diff, mLocalPos);
        target = mLocalPos;
    }

    local_mtx.setTranslation(target);
    mBoneHandle.setMtx(local_mtx);

    if (auto* model = mActor->getModel()) {
        const gsys::BoneAccessKey key = mBoneHandle.getBoneKey();
        if (key.isValid()) {
            sead::Matrix34f old_mtx;
            sead::Vector3f scale;
            model->getUnits()[key.model_unit_index]->mModelUnit->getBoneLocalMatrix(
                &old_mtx, &scale, key.bone_index);
            model->setBoneLocalMatrix(key, local_mtx, scale);
        }
    }
}

void ClothReactionBgGround::resetBone() {
    bind();
    mIsTouching = false;
    const bool use_reset_pos = mUseResetPos;
    auto* physics = mActor->getPhysics();
    if (use_reset_pos) {
        activateCloth(physics, mClothName);
        mLocalPos = mResetPos;
        updateBone(0.0f, mResetPos, sead::Vector3f::ey);
    } else {
        deactivateCloth(physics, mClothName);
    }
}

void ClothReactionBgGround::calc() {
    sead::Vector3f pos;
    sead::Vector3f normal;
    if (getGroundContactPosAndNormal(&pos, &normal) || getBgSensorGroundContact(&pos, &normal)) {
        sead::Vector3f dir;
        mActor->getMtx().getTranslation(dir);
        dir -= pos;
        dir.normalize();
        const f32 dot = dir.dot(normal);
        if (dot < 0.0f)
            pos.setScaleAdd(dot, normal, pos);

        if (!mIsTouching) {
            setLocalPosFromWorldPos(pos);
            activateCloth();
            mIsTouching = true;
        }
        updateBone(mOffset, pos, normal);
    } else if (mIsTouching) {
        if (mUseResetPos) {
            moveToResetPos();
        } else {
            deactivateCloth();
        }
        mIsTouching = false;
        mBoneHandle.setMtx(sead::Matrix34f::ident);
    }
}

bool ClothReactionBgGround::getGroundContactPosAndNormal(sead::Vector3f* pos,
                                                         sead::Vector3f* normal) {
    auto* controller = mActor->getCharacterController();
    if (!controller || !controller->sub_7100F5F14C())
        return false;

    controller->getGroundNormal(normal);
    if (controller->getFlags118().isOn(0x10)) {
        *pos = controller->sub_7100F609C0();
    } else if (auto* contact = getOnGroundContactForActor(mActor, 0)) {
        *pos = contact->pos;
    } else {
        controller->getPosition(pos);
    }
    return true;
}

// NON_MATCHING: the order of three instructions before the loop is different
bool ClothReactionBgGround::getBgSensorGroundContact(sead::Vector3f* pos, sead::Vector3f* normal) {
    const auto* body = findBgSensorBody();
    if (!body)
        return false;

    auto* contacts = body->getContactPointInfo();
    if (!contacts)
        return false;

    sead::Vector3f actor_pos;
    mActor->getMtx().getTranslation(actor_pos);
    f32 min_distance = sead::Mathf::infinity();
    bool found = false;
    for (auto it = contacts->begin(), end = contacts->end(); it != end; ++it) {
        const sead::Vector3f up = -(*it)->separating_normal;
        if (!(up.dot(sead::Vector3f::ey) >= sead::Mathf::cos(sead::Mathf::piHalf() / 2)))
            continue;

        const sead::Vector3f point_pos =
            it.getPointPosition(ksys::phys::ContactPointInfo::Iterator::Point::BodyB);
        const sead::Vector3f diff = point_pos - actor_pos;
        if (!found || diff.length() < min_distance) {
            *pos = point_pos;
            *normal = up;
            min_distance = diff.length();
            found = true;
        }
    }
    return found;
}

ksys::phys::RigidBody* ClothReactionBgGround::findBgSensorBody() {
    if (auto* body = mActor->findPhysicsBody(getStr_EntitySensor().cstr(), "BgSensor"))
        return const_cast<ksys::phys::RigidBody*>(body);
    if (mActor->getProfile().include("Weapon"))
        return mActor->getMainBody();
    return nullptr;
}

bool ClothReactionBgGround::isBodyInactive() {
    auto* controller = mActor->getCharacterController();
    auto* body = findBgSensorBody();
    if (controller || !body)
        return false;
    if (body->isActive())
        return false;
    // The result is unused.
    mActor->getProfile().include("Weapon");
    return true;
}

void ClothReactionWall::resetBone() {
    bind();
    mIsTouching = false;
    deactivateCloth();
}

void ClothReactionWall::calc() {
    auto* controller = mActor->getCharacterController();
    if (!controller)
        return;

    if (controller->sub_7100F5F128()) {
        const auto& normal = controller->sub_7100F5F140();
        const auto& pos = controller->sub_7100F5F134();
        if (!mIsTouching) {
            setLocalPosFromWorldPos(pos);
            activateCloth();
            mIsTouching = true;
        }
        updateBone(mOffset, pos, normal);
    } else if (mIsTouching) {
        deactivateCloth();
        mIsTouching = false;
    }
}

void ClothReactionDamage::resetBone() {
    bind();
    deactivateCloth();
}

void ClothReactionDamage::calc() {
    if (!mIsReacting)
        return;

    sead::Matrix34f mtx = mBoneHandle.getMtx();
    mTimer.update();
    if (mTimer.hasEnded()) {
        mIsReacting = false;
        deactivateCloth();
        mtx = sead::Matrix34f::ident;
        mtx.setTranslation(mResetPos);
    } else {
        sead::Vector3f pos;
        mtx.getTranslation(pos);
        sead::Vector3f velocity = mVelocity;
        velocity *= ksys::VFR::instance()->getDeltaFrame();
        pos += velocity;
        mtx.setTranslation(pos);
    }
    mBoneHandle.setMtx(mtx);
}

void ClothReactionDamage::start(const sead::Matrix34f& mtx, const sead::Vector3f& dir,
                                const sead::Vector3f& vec) {
    mIsReacting = true;
    sead::Vector3f velocity = dir;
    velocity *= mSpeed / 30.0f;

    sead::Matrix34f inverse;
    inverse.setInverse(mActor->getMtx());
    mStartMtx.setMul(inverse, mtx);
    mVelocity.setRotated(inverse, velocity);
    _120.setRotated(inverse, vec);
    mBoneHandle.setMtx(mStartMtx);

    activateCloth();
    mTimer.reset(mActiveTime * ksys::VFR::instance()->getFrameRate());
}

void ClothReactionPlayerMtx::resetBone() {
    if (!mBoneName.isEmpty()) {
        mActor->removeBoneHandle(&mBoneHandle);
        mBoneHandle.setName(mBoneName);
        mBoneHandle.setEnabledMaybe(true);
        mActor->addBoneHandle(&mBoneHandle, false);
    }
    activate();
}

void ClothReactionPlayerMtx::calc() {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&PlayerInfo::instance()->getPlayerLink(), &accessor);
    mBoneHandle.setMtx(accessor.getActorMtx());
}

void ClothReactionBoneUnit::calc() {}

ClothReactionUnit* ClothReactionUnit::make(sead::Heap* heap, ksys::act::Actor* actor) {
    auto* unit = new (heap) ClothReactionUnit();
    if (unit && !unit->init(heap, actor)) {
        delete unit;
        unit = nullptr;
    }
    return unit;
}

bool ClothReactionUnit::init(sead::Heap* heap, ksys::act::Actor* actor) {
    if (!actor)
        return false;
    mActor = actor;

    {
        ClothReactionDamage::Arg arg;
        arg.active_time = mActor->getParam()
                              ->getRes()
                              .mGParamList->getClothReaction()
                              ->mAtkCollidableActiveTime.ref();
        arg.cloth_name =
            mActor->getParam()->getRes().mGParamList->getClothReaction()->mAtkCollidableName.ref();
        arg.bone_name = mActor->getParam()
                            ->getRes()
                            .mGParamList->getClothReaction()
                            ->mAtkCollidableBoneName.ref();
        arg.reset_pos = mActor->getParam()
                            ->getRes()
                            .mGParamList->getClothReaction()
                            ->mAtkCollidableResetPos.ref();
        arg.speed =
            mActor->getParam()->getRes().mGParamList->getClothReaction()->mAtkCollidableSpeed.ref();
        mDamage = makeSubUnit<ClothReactionDamage>(heap, actor, arg);
    }

    {
        ClothReactionBgGround::Arg arg;
        arg.cloth_name = mActor->getParam()
                             ->getRes()
                             .mGParamList->getClothReaction()
                             ->mGroundCollidableName.ref();
        arg.bone_name = mActor->getParam()
                            ->getRes()
                            .mGParamList->getClothReaction()
                            ->mGroundCollidableBoneName.ref();
        arg.offset = mActor->getParam()
                         ->getRes()
                         .mGParamList->getClothReaction()
                         ->mGroundCollidableOffset.ref();
        arg.use_reset_pos = mActor->getParam()
                                ->getRes()
                                .mGParamList->getClothReaction()
                                ->mUseGroundCollidableResetPos.ref();
        arg.reset_pos = mActor->getParam()
                            ->getRes()
                            .mGParamList->getClothReaction()
                            ->mGroundCollidableResetPos.ref();
        arg.move_speed = mActor->getParam()
                             ->getRes()
                             .mGParamList->getClothReaction()
                             ->mGroundCollidableMoveSpeed.ref() /
                         30.0f;
        mBgGround = makeSubUnit<ClothReactionBgGround>(heap, actor, arg);
    }

    {
        ClothReactionWall::Arg arg;
        arg.bone_name = mActor->getParam()
                            ->getRes()
                            .mGParamList->getClothReaction()
                            ->mWallCollidableBoneName.ref();
        arg.cloth_name =
            mActor->getParam()->getRes().mGParamList->getClothReaction()->mWallCollidableName.ref();
        arg.offset = mActor->getParam()
                         ->getRes()
                         .mGParamList->getClothReaction()
                         ->mWallCollidableOffset.ref();
        mWall = makeSubUnit<ClothReactionWall>(heap, actor, arg);
    }

    {
        ClothReactionPlayerMtx::Arg arg;
        arg.bone_name = mActor->getParam()
                            ->getRes()
                            .mGParamList->getClothReaction()
                            ->mPlayerCollidableBoneName.ref();
        arg.cloth_name = mActor->getParam()
                             ->getRes()
                             .mGParamList->getClothReaction()
                             ->mPlayerCollidableName.ref();
        mPlayerMtx = makeSubUnit<ClothReactionPlayerMtx>(heap, actor, arg);
    }

    return mDamage || mBgGround || mWall || mPlayerMtx;
}

void ClothReactionUnit::unbindBoneHandles() {
    if (mDamage)
        mDamage->unbindBoneHandle();
    if (mBgGround)
        mBgGround->unbindBoneHandle();
    if (mWall)
        mWall->unbindBoneHandle();
    if (mPlayerMtx)
        mPlayerMtx->unbindBoneHandle();
}

void ClothReactionUnit::updateDamageReaction() {
    auto* damage_mgr = sead::DynamicCast<DamageMgr>(mActor->getDamageMgr());
    if (!damage_mgr || damage_mgr->getField54() == -1)
        return;

    damage_mgr->getField50();
    auto* source = damage_mgr->getDamageSourceProcLink();
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(source, &accessor);
    const auto& attacker_mtx = accessor.getActorMtx();
    accessor.getVelocity();
    const auto& ang_velocity = accessor.getAngVelocity();

    sead::Vector3f pos;
    damage_mgr->getPosition(&pos);
    sead::Vector3f dir{0, 0, 0};
    damage_mgr->getDamageDirection(&dir);

    sead::Matrix34f mtx = attacker_mtx;
    mtx.setTranslation(pos);
    if (mDamage)
        mDamage->start(mtx, dir, ang_velocity);
}

void ClothReactionUnit::preCalcMaybe() {
    calcSubUnit(mDamage);
    calcSubUnit(mPlayerMtx);
    updateDamageReaction();
}

void ClothReactionUnit::calcGroundUnits() {
    calcSubUnit(mBgGround);
    calcSubUnit(mWall);
}

}  // namespace uking::act
