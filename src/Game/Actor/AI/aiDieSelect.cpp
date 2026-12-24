#include "Game/Actor/AI/aiDieSelect.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

DieSelect::DieSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

DieSelect::~DieSelect() = default;

bool DieSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void DieSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    actor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_1000000);
    actor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_2000000);

    s32 damage_type = -1;
    s32 attack_type = -1;
    bool a3 = false;
    bool is_sneak_attack = false;
    if (auto* damage_mgr = act::getDamageManager(actor)) {
        damage_type = damage_mgr->getField54();
        attack_type = damage_mgr->getField50();
        a3 = damage_mgr->checkDamageFlags(1);
        is_sneak_attack = damage_mgr->checkDamageFlags(10);
    }
    changeToDieState(attack_type, damage_type, a3, is_sneak_attack);
}

void DieSelect::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        prepareDrop();
        callDeleteAndCreateDropAndEmit(mActor, 0);
        setFinished();
    }
}

void DieSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

static bool isNormalDamageType(s32 damage_type) {
    switch (damage_type) {
    case 1:
    case 2:
    case 5:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 17:
    case 20:
    case 21:
    case 22:
    case 27:
    case 30:
    case 31:
        return true;
    default:
        return false;
    }
}

void DieSelect::changeToDieState(s32 attack_type, s32 damage_type, bool a3, bool is_sneak_attack) {
    if (damage_type == 0x22) {
        changeChild("消滅");
    } else if (is_sneak_attack) {
        *mActor->getLife() = 0;
        changeChild("被暗殺");
    } else if (a3) {
        *mActor->getLife() = 0;
        changeChild("被特効");
    } else if (damage_type == 0x20) {
        changeChild("溺死");
    } else if (act::isFallDamageTypeMaybe(damage_type)) {
        *mActor->getLife() = 0;
        changeChild("落下死");
    } else if (isWetDeath(attack_type, damage_type)) {
        changeChild("濡死");
    } else {
        const bool is_normal = isNormalDamageType(damage_type);
        *mActor->getLife() = 0;
        if (damage_type == 0x17 || is_normal)
            changeChild("死亡");
        else
            changeChild("自然死");
    }
}

bool DieSelect::isWetDeath(s32 attack_type, s32 damage_type) const {
    return attack_type == 0x16 && damage_type == 0x1d;
}

void DieSelect::loadParams_() {}

}  // namespace uking::ai
