#include "Game/Actor/AI/aiDistanceLostCheck.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

DistanceLostCheck::DistanceLostCheck(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

DistanceLostCheck::~DistanceLostCheck() = default;

bool DistanceLostCheck::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void DistanceLostCheck::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void DistanceLostCheck::calc_() {
    mLostTimer.updateOrReset(isTargetLost());

    auto* child = getCurrentChild();
    if (child->isChangeable() && mLostTimer.value <= 0)
        setFailed();
    child->setDynamicParam(*mTargetPos_d, "TargetPos");
}

void DistanceLostCheck::leave_() {
    ksys::act::ai::Ai::leave_();
}

// NON_MATCHING: regalloc
bool DistanceLostCheck::isBeyondLostDistance() const {
    const f32& range = *mLostRange_s;
    const sead::Vector3f diff = mActor->getMtx().getTranslation() - *mTargetPos_d;
    return diff.squaredLength() > sead::Mathf::square(range + mLostRangeOffset);
}

// NON_MATCHING: regalloc
bool DistanceLostCheck::isTargetLost() {
    return isBeyondLostDistance();
}

void DistanceLostCheck::loadParams_() {
    getStaticParam(&mLostTimer_s, "LostTimer");
    getStaticParam(&mAddAwarenessRangeType_s, "AddAwarenessRangeType");
    getStaticParam(&mLostRange_s, "LostRange");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
