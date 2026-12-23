#include "Game/Actor/Behavior/behaviorSetEnemyChemicalPower.h"

namespace uking::behavior {

SetEnemyChemicalPower::SetEnemyChemicalPower(const InitArg& arg) : SetChemicalPowerBase(arg) {}

SetEnemyChemicalPower::~SetEnemyChemicalPower() = default;

bool SetEnemyChemicalPower::init_(sead::Heap* heap) {
    return SetChemicalPowerBase::init_(heap);
}

void SetEnemyChemicalPower::enter() {
    SetChemicalPowerBase::enter();
}

void SetEnemyChemicalPower::calc() {
    SetChemicalPowerBase::calc();
}

void SetEnemyChemicalPower::leave() {
    SetChemicalPowerBase::leave();
}

void SetEnemyChemicalPower::loadParams() {
    SetChemicalPowerBase::loadParams();
}

// FIXME: implement
void SetEnemyChemicalPower::setChemicalPowerEnabled(bool enabled) {}

}  // namespace uking::behavior
