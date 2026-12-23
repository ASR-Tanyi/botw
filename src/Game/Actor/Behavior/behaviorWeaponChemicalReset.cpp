#include "Game/Actor/Behavior/behaviorWeaponChemicalReset.h"

namespace uking::behavior {

WeaponChemicalReset::WeaponChemicalReset(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

WeaponChemicalReset::~WeaponChemicalReset() = default;

bool WeaponChemicalReset::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void WeaponChemicalReset::enter() {}

void WeaponChemicalReset::calc() {}

void WeaponChemicalReset::leave() {}

void WeaponChemicalReset::loadParams() {}

}  // namespace uking::behavior
