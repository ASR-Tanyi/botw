#include "Game/Actor/AI/aiDieSelectBombPlus.h"

namespace uking::ai {

DieSelectBombPlus::DieSelectBombPlus(const InitArg& arg) : DieSelect(arg) {}

DieSelectBombPlus::~DieSelectBombPlus() = default;

bool DieSelectBombPlus::init_(sead::Heap* heap) {
    return DieSelect::init_(heap);
}

void DieSelectBombPlus::enter_(ksys::act::ai::InlineParamPack* params) {
    DieSelect::enter_(params);
}

void DieSelectBombPlus::calc_() {
    DieSelect::calc_();
}

void DieSelectBombPlus::leave_() {
    DieSelect::leave_();
}

void DieSelectBombPlus::changeToDieState(s32 attack_type, s32 damage_type, bool a3,
                                         bool is_sneak_attack) {
    if (attack_type == 4)
        changeChild("爆死");
    else
        DieSelect::changeToDieState(attack_type, damage_type, a3, is_sneak_attack);
}

void DieSelectBombPlus::loadParams_() {
    DieSelect::loadParams_();
}

}  // namespace uking::ai
