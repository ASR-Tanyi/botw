#include "Game/Actor/Action/actionTurnBase.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

TurnBase::TurnBase(const InitArg& arg) : ActionEx(arg) {}

void TurnBase::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!mActor->getCharacterController())
        return;

    sead::Vector3f up;
    getUpDir(&up);
    const f32 rot_speed = mActor->getAngVelocity().length();
    mRotSpeed.value = mRotSpeed.prev_value = rot_speed;
    act::initActorRotationMatrix2(&mRotMtx, mActor);

    sead::Vector3f target_dir = *mTargetPos_d;
    target_dir -= mActor->getMtx().getTranslation();
    ksys::util::projectOnPlane(&target_dir, target_dir, up);
    target_dir.normalize();

    sead::Vector3f front_dir;
    mActor->getMtx().getBase(front_dir, 2);
    ksys::util::projectOnPlane(&front_dir, front_dir, up);
    front_dir.normalize();

    f32 angle;
    sead::Vector3f axis;
    ksys::util::calcRotationAxisAndAngle(&axis, &angle, front_dir, target_dir, sead::Vector3f::ey);
    mActor->getASList()->x_6(sead::Mathf::rad2deg(angle) * axis.y, 9, 0);

    if (*mIsChangeable_s)
        mFlags.set(Flag::Changeable);
    else
        mFlags.reset(Flag::Changeable);
}

void TurnBase::leave_() {
    ActionEx::leave_();
}

void TurnBase::loadParams_() {
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mFinRotate_s, "FinRotate");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mBaseRotRatio_s, "BaseRotRatio");
    getStaticParam(&mIsFollowGround_s, "IsFollowGround");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mRotMinSpeedRatio_s, "RotMinSpeedRatio");
}

void TurnBase::calc_() {
    auto* controller = mActor->getCharacterController();
    if (!controller) {
        setFailed();
        return;
    }

    sead::Vector3f up;
    getUpDir(&up);
    act::getActorRotationMatrix2(&mRotMtx, mActor);
    applyPosReduceRatio(*mPosReduceRatio_s);

    sead::Vector3f target_dir = *mTargetPos_d;
    target_dir -= mActor->getMtx().getTranslation();
    ksys::util::projectOnPlane(&target_dir, target_dir, up);
    target_dir.normalize();

    mRotSpeed.lerp(*mRotSpd_s, 0.16f, *mRotSpd_s);
    mRotSpeed.updateStats();

    sead::Vector3f ground_normal;
    if (!*mIsFollowGround_s || !controller->sub_7100F5F234(&ground_normal))
        ground_normal = up;

    sead::Vector3f front_dir;
    getFrontDir(&front_dir);
    act::rotateMatrixTowardsDir2(&mRotMtx, target_dir, ground_normal, *mBaseRotRatio_s,
                                 mRotSpeed.value, mRotSpeed.value * *mRotMinSpeedRatio_s, true);
    act::setCharacterControllerRotationMatrix2(mRotMtx, controller);
    adjustTargetDir(&target_dir);
    if (canFinish() && ((target_dir.x == 0 && target_dir.y == 0 && target_dir.z == 0) ||
                        front_dir.dot(target_dir) >= sead::Mathf::cos(*mFinRotate_s))) {
        setFinished();
    }
}

// NON_MATCHING: different store order
void TurnBase::getUpDir(sead::Vector3f* dir) {
    if (auto* controller = mActor->getCharacterController()) {
        sead::Vector3f up = -controller->getGravity();
        if (up.normalize() < sead::Mathf::epsilon())
            up.set(sead::Vector3f::ey);
        dir->set(up);
    } else {
        *dir = sead::Vector3f(sead::Vector3f::ey);
    }
}

void TurnBase::getFrontDir(sead::Vector3f* dir) {
    mActor->getMtx().getBase(*dir, 2);
    dir->y = 0;
    dir->normalize();
}

void TurnBase::applyPosReduceRatio(f32 ratio) {
    if (auto* controller = mActor->getCharacterController()) {
        act::dampCharacterControllerVelocityExceptAlongDir(controller, controller->getGravity(),
                                                           ratio);
    }
}

void TurnBase::adjustTargetDir(sead::Vector3f* dir) {
    dir->y = 0;
    dir->normalize();
}

}  // namespace uking::action
