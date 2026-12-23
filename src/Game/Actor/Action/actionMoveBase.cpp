#include "Game/Actor/Action/actionMoveBase.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

MoveBase::MoveBase(const InitArg& arg) : ActionEx(arg) {}

void MoveBase::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* controller = mActor->getCharacterController();
    if (!controller)
        return;

    const auto& velocity = mActor->getVelocity();
    mSpeed = sead::Mathf::sqrt(velocity.x * velocity.x + velocity.z * velocity.z);
    act::initActorRotationMatrix2(&mRotMtx, mActor);

    const f32 rot_speed = mActor->getAngVelocity().length();
    mRotSpeed = rot_speed > *mRotSpd_s ? *mRotSpd_s : rot_speed;

    mMoveDir.e = mTargetPos_d->e;
    mMoveDir -= mActor->getMtx().getTranslation();
    mMoveDir.normalize();

    controller->sub_7100F60AE0();
    act::setCharacterControllerMoveSpeedPerFrame(controller, mSpeed);

    _9c = 0;
    _a0 = 0;
    _a4 = 1.0f;
    mFlags.set(Flag::Changeable);
}

void MoveBase::leave_() {
    ActionEx::leave_();
}

void MoveBase::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mWallHitLimitTime_s, "WallHitLimitTime");
    getStaticParam(&mMoveAngCliffLimitTime_s, "MoveAngCliffLimitTime");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mFinRadius_s, "FinRadius");
    getStaticParam(&mFinRotate_s, "FinRotate");
    getStaticParam(&mBaseRotRatio_s, "BaseRotRatio");
    getStaticParam(&mAccRatio_s, "AccRatio");
    getStaticParam(&mJumpUpSpeedReduceRatio_s, "JumpUpSpeedReduceRatio");
    getStaticParam(&mFollowGround_s, "FollowGround");
    getStaticParam(&mIgnoreLastCurve_s, "IgnoreLastCurve");
    getStaticParam(&mIgnoreDecelerationFrontCliff_s, "IgnoreDecelerationFrontCliff");
    getStaticParam(&mIgnoreMoveDirCoHit_s, "IgnoreMoveDirCoHit");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void MoveBase::calc_() {
    ActionEx::calc_();
}

void MoveBase::getMoveDir(sead::Vector3f* dir) {
    mActor->getMtx().getBase(*dir, 2);
    dir->normalize();
    dir->y = 0;
    dir->normalize();
}

void MoveBase::onReachTarget() {
    setFinished();
}

void MoveBase::rotateToMoveDir(ksys::phys::CharacterController* controller,
                               const sead::Vector3f& dir) {
    act::getActorRotationMatrix2(&mRotMtx, mActor);
    const f32 ratio = *mBaseRotRatio_s;
    const f32 max_rot_speed = *mRotSpd_s;
    ksys::VFR::lerp(&mRotSpeed, max_rot_speed, ratio);

    sead::Vector3f up;
    if (!*mFollowGround_s || !controller->sub_7100F5F234(&up)) {
        sead::Vector3f gravity_dir = -controller->getGravity();
        if (gravity_dir.normalize() < sead::Mathf::epsilon())
            gravity_dir.set(sead::Vector3f::ey);
        up.set(gravity_dir);
    }

    sead::Matrix34f mtx;
    ksys::util::makeMtxFromFrontAndUpMaybe(&mtx, dir, up, sead::Vector3f::zero, true);
    act::rotateMtx33TowardsMtx34Eased2(&mRotMtx, mtx, ratio, mRotSpeed, mRotSpeed * 0.25f);

    const f32 rot_speed = mActor->getAngVelocity().length();
    if (mRotSpeed > rot_speed)
        mRotSpeed = rot_speed;
    act::setCharacterControllerRotationMatrix2(mRotMtx, controller);
}

}  // namespace uking::action
