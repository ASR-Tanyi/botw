#include "Game/Actor/Behavior/behaviorSetChemicalPowerBase.h"

namespace uking::behavior {

void SetChemicalPowerBase::setChemicalPowerEnabled(bool enabled) {}

SetChemicalPowerBase::SetChemicalPowerBase(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

SetChemicalPowerBase::~SetChemicalPowerBase() = default;

bool SetChemicalPowerBase::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SetChemicalPowerBase::enter() {}

void SetChemicalPowerBase::calc() {}

// FIXME: implement
void SetChemicalPowerBase::leave() {}

void SetChemicalPowerBase::loadParams() {
    getStaticParam(&mIsSetOn_s, "IsSetOn");
    getStaticParam(&mIsOnOffensive_s, "IsOnOffensive");
}

}  // namespace uking::behavior
