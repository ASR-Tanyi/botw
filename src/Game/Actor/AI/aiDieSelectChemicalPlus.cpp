#include "Game/Actor/AI/aiDieSelectChemicalPlus.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

DieSelectChemicalPlus::DieSelectChemicalPlus(const InitArg& arg) : DieSelect(arg) {}

DieSelectChemicalPlus::~DieSelectChemicalPlus() = default;

bool DieSelectChemicalPlus::init_(sead::Heap* heap) {
    return DieSelect::init_(heap);
}

void DieSelectChemicalPlus::enter_(ksys::act::ai::InlineParamPack* params) {
    DieSelect::enter_(params);
}

void DieSelectChemicalPlus::calc_() {
    DieSelect::calc_();
}

void DieSelectChemicalPlus::leave_() {
    DieSelect::leave_();
}

void DieSelectChemicalPlus::changeToDieState(s32 attack_type, s32 damage_type, bool a3,
                                             bool is_sneak_attack) {
    enum class Type { None, Burn, Freeze, Shock };
    Type type = Type::None;
    switch (damage_type) {
    case 18:
        type = Type::Burn;
        break;
    case 3:
        type = Type::Freeze;
        break;
    case 4:
        type = Type::Shock;
        break;
    case -1:
    case 0:
    case 1:
    case 2:
    case 5:
    case 29:
    case 30:
    case 31:
        switch (attack_type) {
        case 9:
        case 19:
            type = Type::Burn;
            break;
        case 10:
            type = Type::Freeze;
            break;
        case 11:
            type = Type::Shock;
            break;
        }
        break;
    }

    if (type == Type::Burn) {
        *mActor->getLife() = 0;
        auto* damage_mgr = act::getDamageManager(mActor);
        if (damage_mgr && damage_mgr->checkDamageFlags(12))
            changeChild("焼特効死");
        else
            changeChild("焼死");
    } else if (type == Type::Freeze) {
        *mActor->getLife() = 0;
        auto* damage_mgr = act::getDamageManager(mActor);
        if (damage_mgr && damage_mgr->checkDamageFlags(12))
            changeChild("凍特効死");
        else
            changeChild("凍死");
    } else if (type == Type::Shock) {
        *mActor->getLife() = 0;
        changeChild("感電死");
    } else {
        DieSelect::changeToDieState(attack_type, damage_type, a3, is_sneak_attack);
    }
}

void DieSelectChemicalPlus::loadParams_() {
    DieSelect::loadParams_();
}

}  // namespace uking::ai
