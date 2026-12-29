#include "Game/Actor/Damage/actDamageStatus.h"
#include "Game/Actor/Damage/actChemicalAttackInfo.h"
#include "Game/Actor/Damage/actDamageMgr.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actHitInfo.h"
#include "Game/Actor/actSensorUtil.h"
#include "KingSystem/Chemical/chmObjectSet.h"
#include "KingSystem/Chemical/chmWorld.h"
#include "KingSystem/World/worldChemicalMgr.h"
#include "KingSystem/World/worldManager.h"

namespace uking::act {

const ksys::res::DamageParam* DamageStatus::getDamageParam() const {
    if (!mActor)
        return nullptr;
    auto* param = mActor->getParam();
    return param ? param->getRes().mDamageParam : nullptr;
}

void DamageStatus::requestDamage(const StatusDamage& damage) {
    if (auto* damage_mgr = sead::DynamicCast<DamageManagerBase>(mActor->getDamageMgr()))
        damage_mgr->applyRequestedDamage(damage);
}

void DamageStatus::addLifeClamped(s32 amount) {
    auto* actor = mActor;
    auto* life = actor->getLife();
    if (!life)
        return;

    const s32 max_life = actor->getMaxLife();
    *life += amount;
    if (*life > max_life)
        *life = max_life;
    else if (*life < 0)
        *life = 0;
}

void DamageStatus::endEnvironmentStatuses() {
    endStatus(PoisonBog);
    endStatus(ColdWater);
    endStatus(HotWater);
    endStatus(Lava);
}

void DamageStatus::endCurseStatus() {
    endStatus(Curse);
}

void DamageStatus::updateFromActor() {
    auto* actor = mActor;
    setFlag8(actor->isStruckByLightning());
    mFlags.reset(0x10);
    updateDamageStatusChemicalElement();
    if (auto* chemical = actor->getChemicalStuff())
        setFlag20(chemical->getFlagsC().isOn(1));

    if (mChemicalAttackInfoIdx < 0 || getNumSensorAttackInfo(mActor) <= mChemicalAttackInfoIdx)
        return;

    auto* info = getSensorAttackInfo(mActor, mChemicalAttackInfoIdx);
    if (!info || isSilentKillAttack(actor, info))
        return;

    if (info->flags & 9)
        mFlags.set(0x10);

    if (!info->hasAttackType(0x800) || info->isFlag2Set())
        return;

    if (info->flags & 9)
        applyShieldOrSelfChemicalToActor(actor, &info->_e8, info->body, true, info->_f8);
    else
        applyOwnChemicalToActor(actor, &info->_e8, info->body, false, info->_f8);
}

void DamageStatus::updateDamageStatusChemicalElement() {
    auto* actor = mActor;
    mChemicalAttackInfoIdx = -1;
    auto* damage_mgr = static_cast<DamageMgr*>(getDamageManager(actor));
    ChemicalAttackInfo info;
    ChemicalAttackOptions options{false, false, false};
    auto* chemical = actor->getChemicalStuff();
    if (!chemical)
        return;

    s32 current_idx = -1;
    if (damage_mgr && damage_mgr->getAttackInfoIdx() >= 0) {
        current_idx = damage_mgr->getAttackInfoIdx();
        if (getNumSensorAttackInfo(actor) > current_idx) {
            auto* attack_info = getSensorAttackInfo(actor, damage_mgr->getAttackInfoIdx());
            if (!isSilentKillAttack(actor, attack_info) &&
                getAttackChemicalElementInfo(&info, chemical, attack_info, &options)) {
                mChemicalAttackInfoIdx = current_idx;
                return;
            }
        }
    }

    for (s32 i = 0, num = getNumSensorAttackInfo(actor); i < num; ++i) {
        if (i == current_idx)
            continue;
        auto* attack_info = getSensorAttackInfo(actor, i);
        if (!attack_info->hasAttackType(0x800) || isSilentKillAttack(actor, attack_info))
            continue;
        if (getAttackChemicalElementInfo(&info, chemical, attack_info, &options)) {
            mChemicalAttackInfoIdx = i;
            return;
        }
    }
}

void DamageStatus::setInvincible(bool invincible) {
    if (invincible) {
        if (mFlags.isOn(1))
            return;
        for (s32 i = 0; i < NumStatusTypes; ++i)
            endStatus(i);
    } else if (!mFlags.isOn(1)) {
        return;
    }

    setChemicalImmune(invincible);
    mFlags.change(1, invincible);
}

bool isWorldChemicalFlag10SetMaybe() {
    auto* world = ksys::world::Manager::instance();
    if (!world)
        return false;
    auto* chemical_mgr = world->getChemicalMgr();
    if (!chemical_mgr)
        return false;
    const auto* chemical_world = chemical_mgr->getWorld();
    return chemical_world && chemical_world->getFlags().isOn(0x100000);
}

}  // namespace uking::act
