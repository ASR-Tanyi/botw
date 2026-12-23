#include "Game/Actor/Behavior/behaviorNeckRotateToPlayerAndNPC.h"
#include "Game/Actor/AI/aiActorUtil.h"

namespace uking::behavior {

NeckRotateToPlayerAndNPC::NeckRotateToPlayerAndNPC(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

NeckRotateToPlayerAndNPC::~NeckRotateToPlayerAndNPC() = default;

bool NeckRotateToPlayerAndNPC::init_(sead::Heap* heap) {
    return true;
}

void NeckRotateToPlayerAndNPC::enter() {
    findPlayerOrNpcInViewCone();
    mUpdateTimer.reset(*mUpdateInterval_s);
}

// FIXME: implement
void NeckRotateToPlayerAndNPC::findPlayerOrNpcInViewCone() {}

// FIXME: implement
void NeckRotateToPlayerAndNPC::calc() {}

void NeckRotateToPlayerAndNPC::leave() {
    uking::ai::clearBoneControlLookAt(mActor);
}

void NeckRotateToPlayerAndNPC::loadParams() {
    getStaticParam(&mUpdateInterval_s, "UpdateInterval");
    getStaticParam(&mLimitDistance_s, "LimitDistance");
    getStaticParam(&mLimitAngle_s, "LimitAngle");
    getStaticParam(&mIsUseAwnSight_s, "IsUseAwnSight");
}

}  // namespace uking::behavior
