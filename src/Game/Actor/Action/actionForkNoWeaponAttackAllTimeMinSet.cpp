#include "Game/Actor/Action/actionForkNoWeaponAttackAllTimeMinSet.h"

namespace uking::action {

ForkNoWeaponAttackAllTimeMinSet::ForkNoWeaponAttackAllTimeMinSet(const InitArg& arg)
    : ForkNoWeaponAttackAllTime(arg) {}

ForkNoWeaponAttackAllTimeMinSet::~ForkNoWeaponAttackAllTimeMinSet() = default;

bool ForkNoWeaponAttackAllTimeMinSet::init_(sead::Heap* heap) {
    return ForkNoWeaponAttackAllTime::init_(heap);
}

void ForkNoWeaponAttackAllTimeMinSet::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkNoWeaponAttackAllTime::enter_(params);
}

void ForkNoWeaponAttackAllTimeMinSet::leave_() {
    ForkNoWeaponAttackAllTime::leave_();
}

s32 ForkNoWeaponAttackAllTimeMinSet::getMinDamage() const {
    if (*mMinDamage_s > 0)
        return *mMinDamage_s;
    return getAttackDamage();
}

void ForkNoWeaponAttackAllTimeMinSet::loadParams_() {
    ForkNoWeaponAttackAllTime::loadParams_();
    getStaticParam(&mMinDamage_s, "MinDamage");
}

void ForkNoWeaponAttackAllTimeMinSet::calc_() {
    ForkNoWeaponAttackAllTime::calc_();
}

}  // namespace uking::action
