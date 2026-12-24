#include "Game/Actor/AI/aiDieSelectChemShockPlus.h"

namespace uking::ai {

DieSelectChemShockPlus::DieSelectChemShockPlus(const InitArg& arg) : DieSelectChemicalPlus(arg) {}

DieSelectChemShockPlus::~DieSelectChemShockPlus() = default;

bool DieSelectChemShockPlus::init_(sead::Heap* heap) {
    return DieSelectChemicalPlus::init_(heap);
}

void DieSelectChemShockPlus::enter_(ksys::act::ai::InlineParamPack* params) {
    DieSelectChemicalPlus::enter_(params);
}

void DieSelectChemShockPlus::calc_() {
    DieSelectChemicalPlus::calc_();
}

void DieSelectChemShockPlus::leave_() {
    DieSelectChemicalPlus::leave_();
}

void DieSelectChemShockPlus::changeToDieState(s32 attack_type, s32 damage_type, bool a3,
                                              bool is_sneak_attack) {
    if (damage_type >= 6 && damage_type <= 8)
        changeChild("ショック死");
    else
        DieSelectChemicalPlus::changeToDieState(attack_type, damage_type, a3, is_sneak_attack);
}

void DieSelectChemShockPlus::loadParams_() {
    DieSelectChemicalPlus::loadParams_();
}

}  // namespace uking::ai
