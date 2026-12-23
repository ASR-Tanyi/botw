#include "Game/Actor/Behavior/behaviorAwnHearingParamChange.h"

namespace uking::behavior {

AwnHearingParamChange::AwnHearingParamChange(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

AwnHearingParamChange::~AwnHearingParamChange() = default;

bool AwnHearingParamChange::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void AwnHearingParamChange::enter() {}

void AwnHearingParamChange::calc() {}

// FIXME: implement
void AwnHearingParamChange::leave() {}

void AwnHearingParamChange::loadParams() {
    getStaticParam(&mNoticeRatio_s, "NoticeRatio");
    getStaticParam(&mWarnRatio_s, "WarnRatio");
}

}  // namespace uking::behavior
