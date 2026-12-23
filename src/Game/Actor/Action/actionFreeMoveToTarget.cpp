#include "Game/Actor/Action/actionFreeMoveToTarget.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

FreeMoveToTarget::FreeMoveToTarget(const InitArg& arg) : FreeMove(arg) {}

FreeMoveToTarget::~FreeMoveToTarget() = default;

bool FreeMoveToTarget::init_(sead::Heap* heap) {
    return FreeMove::init_(heap);
}

void FreeMoveToTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    FreeMove::enter_(params);
    resetTimer();
}

void FreeMoveToTarget::leave_() {
    FreeMove::leave_();
}

void FreeMoveToTarget::loadParams_() {
    FreeMove::loadParams_();
    getStaticParam(&mTargetUpdateInterval_s, "TargetUpdateInterval");
    getStaticParam(&mFinishRadius_s, "FinishRadius");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void FreeMoveToTarget::calc_() {
    mTimer.update();
    if (mTimer.hasEnded(0.0f)) {
        if (auto* controller = mActor->getCharacterController())
            initMove(controller);
        resetTimer();
    }
    FreeMove::calc_();
}

bool FreeMoveToTarget::isMoveFinished() {
    const sead::Vector3f diff = mActor->getMtx().getTranslation() - *mTargetPos_d;
    return diff.squaredLength() <= sead::Mathf::square(*mFinishRadius_s);
}

}  // namespace uking::action
