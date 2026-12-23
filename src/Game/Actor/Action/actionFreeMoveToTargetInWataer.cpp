#include "Game/Actor/Action/actionFreeMoveToTargetInWataer.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

FreeMoveToTargetInWataer::FreeMoveToTargetInWataer(const InitArg& arg) : FreeMoveToTarget(arg) {}

FreeMoveToTargetInWataer::~FreeMoveToTargetInWataer() = default;

bool FreeMoveToTargetInWataer::init_(sead::Heap* heap) {
    return FreeMoveToTarget::init_(heap);
}

void FreeMoveToTargetInWataer::enter_(ksys::act::ai::InlineParamPack* params) {
    FreeMoveToTarget::enter_(params);
    auto* controller = mActor->getCharacterController();
    if (!controller) {
        setFailed();
        return;
    }
    if (*mForceUseFrontDir_s) {
        const sead::Vector3f dir = mActor->getMtx().getBase(2);
        controller->setFrontDir(dir);
    }
    mActor->getMtx().getBase(mStartFrontDir, 2);
}

void FreeMoveToTargetInWataer::leave_() {
    FreeMoveToTarget::leave_();
}

void FreeMoveToTargetInWataer::loadParams_() {
    FreeMoveToTarget::loadParams_();
    getStaticParam(&mAllowMoveWaterDepth_s, "AllowMoveWaterDepth");
    getStaticParam(&mForceTurnLimitSpeedStream_s, "ForceTurnLimitSpeedStream");
    getStaticParam(&mIsForceTurnAgainstStream_s, "IsForceTurnAgainstStream");
    getStaticParam(&mForceUseFrontDir_s, "ForceUseFrontDir");
}

void FreeMoveToTargetInWataer::calc_() {
    FreeMoveToTarget::calc_();
}

bool FreeMoveToTargetInWataer::isMoveFinished() {
    const sead::Vector3f diff = mTargetPos - mActor->getMtx().getTranslation();
    return diff.squaredLength() < sead::Mathf::square(*mFinishRadius_s);
}

void FreeMoveToTargetInWataer::updateTargetPos() {
    mTargetPos = *mTargetPos_d;
}

}  // namespace uking::action
