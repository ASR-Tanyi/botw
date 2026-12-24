#include "Game/Actor/AI/aiTargetLostCheck.h"
#include "Game/Actor/AI/aiActorUtil.h"

namespace uking::ai {

TargetLostCheck::TargetLostCheck(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

TargetLostCheck::~TargetLostCheck() = default;

bool TargetLostCheck::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void TargetLostCheck::enter_(ksys::act::ai::InlineParamPack* params) {
    const s32 time = *mLostTimer_s;
    mLostTimer.setRange(time, time * 1.1f);
    mLostTimer.reset();
    changeChild("発見行動", params);
}

void TargetLostCheck::leave_() {
    ksys::act::ai::Ai::leave_();
}

inline bool TargetLostCheck::isTargetLost() const {
    if (!hasEnemyTarget(mActor))
        return true;
    switch (getEnemyTargetStateMaybe(mActor)) {
    case 2:
    case 5:
        return false;
    case 3:
        return *mIsLostByScaffold_s;
    case 4:
        return *mIsLostByTeached_s;
    default:
        return true;
    }
}

void TargetLostCheck::calc_() {
    mLostTimer.updateOrReset(isTargetLost());

    auto* child = getCurrentChild();
    if (!child->isFinished() && !child->isFailed() && child->isChangeable() &&
        mLostTimer.hasEnded()) {
        setFailed();
    }
}

void TargetLostCheck::loadParams_() {
    getStaticParam(&mLostTimer_s, "LostTimer");
    getStaticParam(&mIsLostByScaffold_s, "IsLostByScaffold");
    getStaticParam(&mIsLostByTeached_s, "IsLostByTeached");
}

}  // namespace uking::ai
