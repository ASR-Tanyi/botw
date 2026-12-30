#include "Game/Actor/Damage/actSwarmDamageStatus.h"
#include "Game/Actor/Damage/actChemicalAttackInfo.h"
#include "Game/Actor/Damage/actDamageMgr.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actHitInfo.h"
#include "Game/Actor/actSensorUtil.h"
#include "Game/Actor/actSwarm.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Chemical/chmObjectSet.h"

namespace uking::act {

bool SwarmDamageStatus::init() {
    return true;
}

void SwarmDamageStatus::reset() {
    mActiveStatuses.makeAllZero();
    _28.makeAllZero();
}

inline void SwarmDamageStatus::applyGerudoHeroElectricShock() {
    if (!isGerudoHeroAffect())
        return;

    const s32 amount = getGerudoHeroDamage();
    StatusDamage damage;
    damage.status = Electric;
    damage.damage = amount;
    damage.attack_attr = 0x800;
    damage.flags = 0x80;
    requestDamage(damage);
}

void SwarmDamageStatus::updateStatus() {
    if (mGerudoHeroReceiver.isReceived()) {
        applyGerudoHeroElectricShock();
        mGerudoHeroReceiver.reset();
    }
    updateStatusDamageFromChemicalContacts();
    applyStatusDamageFromChemicalHit();
}

inline void SwarmDamageStatus::startBurn(s32 idx) {
    if (!isBurnable())
        return;

    StatusDamage damage;
    damage.status = Burn;
    damage.damage = getBurnDamage();
    mBurnMemberIdx = idx;
    requestDamage(damage);
    mActiveStatuses.setBit(Burn);
}

inline void SwarmDamageStatus::startIce(s32 idx) {
    if (!isIceable())
        return;

    StatusDamage damage;
    damage.status = Ice;
    damage.damage = getIceDamage();
    mIceMemberIdx = idx;
    requestDamage(damage);
    mActiveStatuses.setBit(Ice);
}

static bool isAttackedByElement(const ChemicalAttackInfo& info, s32 status) {
    if (info.status == status) {
        switch (info.result) {
        case ChemicalAttackInfo::Result::Effective:
        case ChemicalAttackInfo::Result::_3:
            return true;
        default:
            break;
        }
    }
    return false;
}

static bool isElementActive(ksys::act::Chemical* chemical, s32 element) {
    return chemical->getFlagsC().isOn(1) && chemical->getC0() == element;
}

// NON_MATCHING: the loop is unswitched differently
void SwarmDamageStatus::updateStatusDamageFromChemicalContacts() {
    auto* chemicals = mActor->getChemical();
    if (!chemicals)
        return;

    {
        s32 member_idx = -1;
        ChemicalAttackInfo info;
        if (checkChemicalAttackStatusDamage(&info, &member_idx)) {
            const s32 idx = member_idx;
            auto* chemical = idx >= 0 ? chemicals->getExtraObject(idx) : nullptr;
            if (chemical && chemical->isFlag2Set()) {
                if (isAttackedByElement(info, Burn) || isElementActive(chemical, 2)) {
                    if (chemical->getC0() != 2)
                        chemical->ignite(0, 2, 0, true, 0);
                    if (!hasStatus(Burn))
                        startBurn(idx);
                } else if (isAttackedByElement(info, Ice) || isElementActive(chemical, 1)) {
                    if (chemical->getC0() != 1)
                        chemical->freeze();
                    if (!hasStatus(Ice))
                        startIce(idx);
                } else if (isAttackedByElement(info, Electric) || chemical->get1bc() > 0.0f) {
                    if (!hasStatus(Electric))
                        applyElectricStatusDamage(idx);
                }
            }
        }
    }

    if (hasStatus(Burn))
        return;

    const bool is_burnable = isBurnable();
    const bool is_iceable = isIceable();
    const bool is_electricable = isElectricable();
    if (!is_burnable && !is_iceable && !is_electricable)
        return;

    for (s32 i = 0, num = chemicals->getNumExtraObjects(); i < num; ++i) {
        auto* chemical = chemicals->getExtraObject(i);
        if (!chemical)
            return;
        if (!chemical->isFlag2Set())
            continue;

        if (is_burnable && !hasStatus(Burn) &&
            (chemical->getC0() == 2 || (_28.isOn(1) && chemical->isOnFire()))) {
            startBurn(i);
            return;
        }
        if (is_iceable && !hasStatus(Ice) && chemical->getC0() == 1) {
            startIce(i);
            return;
        }
        if (is_electricable && !hasStatus(Electric) && chemical->get1bc() > 0.0f) {
            applyElectricStatusDamage(i);
            return;
        }
    }
}

inline bool SwarmDamageStatus::isAttacked(s32 status, s32* idx) {
    ChemicalAttackInfo info;
    return checkChemicalAttackStatusDamage(&info, idx) && info.status == status && info.has_damage;
}

void SwarmDamageStatus::applyStatusDamageFromChemicalHit() {
    if (isBurnable()) {
        s32 member_idx;
        if (isAttacked(Burn, &member_idx)) {
            getBurnDamage();
            const s32 idx = member_idx;
            if (auto* chemical = getMemberChemical(idx))
                chemical->ignite(0, 2, 0, true, 0);
            if (!hasAnyStatus(1 << Burn | 1 << Ice | 1 << Electric))
                startBurn(idx);
        }
    }

    if (isIceable()) {
        s32 member_idx;
        if (isAttacked(Ice, &member_idx)) {
            getIceDamage();
            const s32 idx = member_idx;
            if (auto* chemical = getMemberChemical(idx))
                chemical->freeze();
            if (!hasAnyStatus(1 << Burn | 1 << Ice | 1 << Electric))
                startIce(idx);
        }
    }

    if (isElectricable()) {
        s32 member_idx;
        if (isAttacked(Electric, &member_idx)) {
            getElectricDamage();
            const s32 idx = member_idx;
            if (auto* chemical = getMemberChemical(idx))
                chemical->set1b4(1.0f);
            if (!hasAnyStatus(1 << Burn | 1 << Ice | 1 << Electric))
                applyElectricStatusDamage(idx);
        }
    }
}

void SwarmDamageStatus::clearChemicalStatusDamage(s32 type, s32 idx) {
    mActiveStatuses.resetBit(type);
    auto* chemical = getMemberChemical(idx);
    if (!chemical)
        return;

    switch (type) {
    case Ice:
        chemical->sub_7100D8EEE0();
        break;
    case Burn:
        chemical->sub_7100D90B78();
        break;
    case Electric:
        chemical->sub_7100D945BC(chemical->sub_7100D945AC(), 1.0f, 1.0f);
        break;
    default:
        break;
    }
}

void SwarmDamageStatus::clearChemicalStatusDamageAll(s32 type) {
    mActiveStatuses.resetBit(type);
    auto* chemicals = mActor->getChemical();
    if (!chemicals)
        return;

    for (s32 i = 0, num = chemicals->getNumExtraObjects(); i < num; ++i) {
        auto* chemical = chemicals->getExtraObject(i);
        if (!chemical)
            return;

        switch (type) {
        case Burn:
            chemical->sub_7100D90B78();
            break;
        case Ice:
            chemical->sub_7100D8EEE0();
            break;
        case Electric:
            chemical->sub_7100D945BC(chemical->sub_7100D945AC(), 1.0f, 1.0f);
            break;
        default:
            break;
        }
    }
}

void SwarmDamageStatus::startStatus(s32 type) {
    switch (type) {
    case Ice:
        if (isIceable())
            startIce(-1);
        break;
    case Burn:
        if (isBurnable())
            startBurn(-1);
        break;
    case Electric:
        if (isElectricable())
            applyElectricStatusDamage(-1);
        break;
    default:
        break;
    }
}

void SwarmDamageStatus::applyElectricStatusDamage(s32 idx) {
    auto* actor = mActor;
    if (!isElectricable())
        return;

    if (idx > 0) {
        auto* chemicals = actor->getChemical();
        auto* chemical = chemicals ? chemicals->getExtraObject(idx) : nullptr;
        if (chemical)
            chemical->sub_7100D945BC(chemical->sub_7100D945AC(), 1.0f, 1.0f);
    }

    StatusDamage damage;
    damage.status = Electric;
    damage.damage = getElectricDamage();
    mElectricMemberIdx = idx;
    requestDamage(damage);
    mActiveStatuses.setBit(Electric);
}

void SwarmDamageStatus::endStatus(s32 type) {
    mActiveStatuses.resetBit(type);
}

void SwarmDamageStatus::updateFromActor() {
    DamageStatus::updateFromActor();
}

bool SwarmDamageStatus::checkChemicalAttackStatusDamage(ChemicalAttackInfo* info, s32* idx) {
    auto* actor = mActor;
    bool has_tag = false;
    if (!getChemicalAttackFromAttackInfo(info, &has_tag, idx)) {
        info->result = ChemicalAttackInfo::Result::Invalid;
        return false;
    }

    if (*idx < 0)
        return false;
    auto* chemical = std::as_const(*actor->getChemical()).getExtraObject(*idx);
    if (!chemical)
        return false;

    switch (info->status) {
    case Burn:
        if (!isBurnCritical()) {
            if (!isBurnable() || !chemical->isIgnitable() ||
                (chemical->getFireResistantLevel() >= 3 &&
                 chemical->getFireResistantLevel() >= info->level)) {
                info->result = ChemicalAttackInfo::Result::Ineffective;
                break;
            }
        }
        if (!has_tag)
            info->result = ChemicalAttackInfo::Result::_3;
        break;
    case Ice:
        if (!isIceCritical() && !isIceable())
            info->result = ChemicalAttackInfo::Result::Ineffective;
        break;
    case Electric:
        if (!isElectricable())
            info->result = ChemicalAttackInfo::Result::Ineffective;
        break;
    default:
        break;
    }
    return true;
}

void SwarmDamageStatus::setChemicalImmune(bool immune) {
    auto* chemicals = mActor->getChemical();
    if (!chemicals)
        return;

    for (s32 i = 0, num = chemicals->getNumExtraObjects(); i < num; ++i) {
        auto* chemical = chemicals->getExtraObject(i);
        if (!chemical)
            return;
        if (immune)
            chemical->sub_7100D8EEE0();
        chemical->setIgniteDisabledMaybe(immune);
        chemical->setFreezeDisabledMaybe(immune);
        chemical->setElectricityDisabledMaybe(immune);
        chemical->sub_7100D90F60(immune);
    }
}

inline s32 SwarmDamageStatus::getMemberIdx(const ksys::phys::RigidBody* body) const {
    if (!body)
        return -1;
    auto* swarm = sead::DynamicCast<Swarm>(mActor);
    return swarm ? swarm->findBody(body) : -1;
}

KSYS_ALWAYS_INLINE inline void SwarmDamageStatus::setAttackInfo(ChemicalAttackInfo* info,
                                                                bool* has_tag, s32* idx,
                                                                SensorAttackInfo* attack_info,
                                                                s32 attack_info_idx) {
    if (info->result == ChemicalAttackInfo::Result::Ineffective) {
        if (info->status == Ice && isIceCritical())
            info->result = ChemicalAttackInfo::Result::Effective;
        if (info->status == Electric && isElectricable())
            info->result = ChemicalAttackInfo::Result::Effective;
    }
    info->power = attack_info->power;
    info->attack_attr = attack_info->attr;
    info->attack_info_idx = attack_info_idx;
    *idx = getMemberIdx(attack_info->body);
    *has_tag = ksys::act::hasTag(&attack_info->_e8, 0xdf7c57f6);
}

bool SwarmDamageStatus::getChemicalAttackFromAttackInfo(ChemicalAttackInfo* info, bool* has_tag,
                                                        s32* idx) {
    auto* actor = mActor;
    auto* damage_mgr = static_cast<DamageMgr*>(getDamageManager(actor));
    ChemicalAttackOptions options;
    options.force_effective = false;
    options.ignore_flags_maybe = true;
    options.is_shield_conductive = false;
    options.force_effective = isBurnCritical();

    auto* chemicals = actor->getChemical();
    if (!chemicals)
        return false;

    const ksys::act::Chemical* chemical = nullptr;
    s32 current_idx = -1;
    if (damage_mgr && damage_mgr->getAttackInfoIdx() >= 0) {
        current_idx = damage_mgr->getAttackInfoIdx();
        if (getNumSensorAttackInfo(actor) > current_idx) {
            auto* attack_info = getSensorAttackInfo(actor, damage_mgr->getAttackInfoIdx());
            if (attack_info && !isSilentKillAttack(actor, attack_info)) {
                const s32 member_idx = getMemberIdx(attack_info->body);
                if (member_idx >= 0)
                    chemical = std::as_const(*chemicals).getExtraObject(member_idx);
                if (chemical &&
                    getAttackChemicalElementInfo(info, chemical, attack_info, &options)) {
                    setAttackInfo(info, has_tag, idx, attack_info, current_idx);
                    return true;
                }
            }
        }
    }

    for (s32 i = 0, num = getNumSensorAttackInfo(actor); i < num; ++i) {
        if (i == current_idx)
            continue;
        auto* attack_info = getSensorAttackInfo(actor, i);
        if (!attack_info || !attack_info->hasAttackType(0x800))
            continue;
        const s32 member_idx = getMemberIdx(attack_info->body);
        if (member_idx >= 0)
            chemical = std::as_const(*chemicals).getExtraObject(member_idx);
        if (chemical && getAttackChemicalElementInfo(info, chemical, attack_info, &options)) {
            setAttackInfo(info, has_tag, idx, attack_info, i);
            return true;
        }
    }
    return false;
}

bool SwarmDamageStatus::receiveMessage(const ksys::Message& message) {
    return mGerudoHeroReceiver.receive(message);
}

}  // namespace uking::act
