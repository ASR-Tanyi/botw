#include "Game/Actor/Behavior/behaviorConditionReset.h"

namespace uking::behavior {

ConditionReset::ConditionReset(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

ConditionReset::~ConditionReset() = default;

bool ConditionReset::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void ConditionReset::enter() {}

void ConditionReset::calc() {}

void ConditionReset::leave() {}

// FIXME: implement
void ConditionReset::onChangeChild() {}

void ConditionReset::loadParams() {
    getStaticParam(&mIsResetBurn_s, "IsResetBurn");
    getStaticParam(&mIsResetIce_s, "IsResetIce");
    getStaticParam(&mIsResetElectric_s, "IsResetElectric");
}

}  // namespace uking::behavior
