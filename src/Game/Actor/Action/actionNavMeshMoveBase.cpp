#include "Game/Actor/Action/actionNavMeshMoveBase.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

NavMeshMoveBase::NavMeshMoveBase(const InitArg& arg) : ActionEx(arg) {}

void NavMeshMoveBase::enter_(ksys::act::ai::InlineParamPack* params) {
    ActionEx::enter_(params);
}

void NavMeshMoveBase::leave_() {
    ActionEx::leave_();
}

void NavMeshMoveBase::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mFinRadius_s, "FinRadius");
    getStaticParam(&mFinRotate_s, "FinRotate");
    getStaticParam(&mAccRatio_s, "AccRatio");
    getStaticParam(&mIsCheckCliff_s, "IsCheckCliff");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void NavMeshMoveBase::calc_() {
    updateMoveSpeed();
    updateRotation();
    if (isTargetInAttackRange())
        setFinished();
}

const sead::Vector3f& NavMeshMoveBase::getTargetPos() const {
    return *mTargetPos_d;
}

void NavMeshMoveBase::setRotationMtx(const sead::Matrix34f& mtx) {
    if (auto* controller = mActor->getCharacterController())
        controller->setRotationMaybe(mtx);
}

void NavMeshMoveBase::applyMoveVelocity(ksys::phys::CharacterController* controller, f32 speed,
                                        const sead::Vector3f& dir) {
    if (!controller)
        return;
    controller->setMoveSpeed(speed * 30.0f);
    act::setCharacterControllerFrontDir(controller, dir);
}

f32 NavMeshMoveBase::getSpeed() const {
    return *mSpeed_s;
}

f32 NavMeshMoveBase::getRotSpd() const {
    return *mRotSpd_s;
}

}  // namespace uking::action
