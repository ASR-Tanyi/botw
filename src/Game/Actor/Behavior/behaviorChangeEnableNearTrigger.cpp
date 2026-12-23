#include "Game/Actor/Behavior/behaviorChangeEnableNearTrigger.h"

namespace uking::behavior {

ChangeEnableNearTrigger::ChangeEnableNearTrigger(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

ChangeEnableNearTrigger::~ChangeEnableNearTrigger() = default;

bool ChangeEnableNearTrigger::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void ChangeEnableNearTrigger::enter() {}

void ChangeEnableNearTrigger::calc() {}

// FIXME: implement
void ChangeEnableNearTrigger::leave() {}

void ChangeEnableNearTrigger::loadParams() {
    getStaticParam(&mEnable_s, "Enable");
    getStaticParam(&mIsRestoreWhenLeave_s, "IsRestoreWhenLeave");
}

}  // namespace uking::behavior
