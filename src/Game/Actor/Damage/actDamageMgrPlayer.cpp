#include "Game/Actor/Damage/actDamageMgrPlayer.h"
#include <math/seadMathCalcCommon.h>
#include "Game/AOC/aocHardModeManager.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actHitInfo.h"
#include "Game/Actor/actSensorUtil.h"
#include "Game/UI/uiUtils.h"
#include "Game/gameControllerEnableMgr.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actImpulseBaseProcLink.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/Resource/Actor/resResourceDamageParam.h"
#include "KingSystem/System/Timer.h"

namespace uking::act {

DamageMgrPlayer::DamageMgrPlayer(ksys::act::Actor* actor) : DamageMgr(actor) {}

DamageMgrPlayer::~DamageMgrPlayer() = default;

void DamageMgrPlayer::resetDamage() {
    _22c = 0;
    DamageMgr::resetDamage();
}

void DamageMgrPlayer::calcDamage() {
    if (auto* player = sead::DynamicCast<PlayerBase>(mActor)) {
        if (_22c > 0.0f) {
            if (!player->_cec.isOn(0x80000000))
                ksys::Timer::update(&_22c, -1.0f);
            _230 = true;
        } else {
            _230 = false;
        }
    }
    DamageMgr::calcDamage();
}

bool DamageMgrPlayer::applyDamage(s32& life) {
    auto* player = sead::DynamicCast<PlayerBase>(mActor);
    if (!player)
        return false;

    if (!ControllerEnableMgr::instance()->isEnabled(ControllerEnableMgr::ControllerType::Player) &&
        !player->_c50.isOnBit(33)) {
        resetDamageState();
        return false;
    }

    if (player->_c50.isOnBit(32)) {
        mCause.setType(ksys::act::DamageCause::Type::_10);
        mCause.setAttackerType(ksys::act::DamageCause::AttackerType::Player);
        const f32 old_life = life;
        life = life < 1 ? 0 : life - 1;
        return old_life != life;
    }

    const s32 player_life = PlayerInfo::instance()->getLifeFromPlayerActor();
    const s32 max_life = PlayerInfo::instance()->getMaxLifeFromPlayerActor();
    s32 new_life = life;
    bool did_damage = false;

    if (player->getEquippedSword() && isOneHitObliterator(player->getEquippedSword(), false)) {
        if (!ui::isPauseMenuScreenNotClosed() && new_life > 1) {
            --new_life;
            did_damage = true;
        }
    }

    if (player->_c50.isOnBit(33) && !(_22c > 0.0f)) {
        mCause = {};
        if (player->isSwimming())
            mCause.setType(ksys::act::DamageCause::Type::Drown);
        else
            mCause.setType(ksys::act::DamageCause::Type::_11);
        mCause.setAttackerType(ksys::act::DamageCause::AttackerType::Player);
        new_life = sead::Mathi::max(new_life - 4, 0);
        did_damage = true;
    }

    if (!player->isEventActiveMaybe()) {
        did_damage |= DamageManagerBase::applyDamage(new_life);
        if (player->_c50.isOnBit(14)) {
            const f32 old_life = new_life;
            new_life = sead::Mathi::max(new_life - player->mExtraDamageMaybe, 0);
            did_damage |= old_life != new_life;
        }
    }

    if (did_damage) {
        if (new_life <= 0) {
            if (player_life == max_life && !isFallDamageTypeMaybe(getField54()) &&
                !(aoc::HardModeManager::instance() &&
                  aoc::HardModeManager::instance()->checkFlag(
                      aoc::HardModeManager::Flag::EnableHardMode) &&
                  aoc::HardModeManager::instance()->isHardModeChangeOn(
                      aoc::HardModeManager::HardModeChange::DisableNoDeathDamage)) &&
                s32(getDamage()) <= player->getNoDeathDamage()) {
                new_life = 1;
            } else {
                new_life = 0;
            }
        }
        life = new_life;
        if (new_life > s32(PlayerInfo::instance()->getMaxHeartValue()))
            player->setExtraLife(new_life - PlayerInfo::instance()->getMaxHeartValue());
        else
            player->setExtraLife(0);
    }

    if (player_life == max_life && new_life == 0 &&
        mCause.getAttackerType() != ksys::act::DamageCause::AttackerType::PressureObj &&
        mCause.getType() != ksys::act::DamageCause::Type::Fall) {
        mCause.setType(ksys::act::DamageCause::Type::_12);
    }
    return did_damage;
}

bool DamageMgrPlayer::addDamage(s32 type, s32 damage, s32 df48, s32 minDmg, s32 f50, s32 f54,
                                s32 f40) {
    auto* player = sead::DynamicCast<PlayerBase>(mActor);
    if (!player || player->isDyingOrRespawning())
        return false;

    if (player->isDarukProtectionEnabled()) {
        if (f54 != 0 && (f54 != 18 || player->isSensorAttackInfoFlag2SetMaybe()))
            damage = 0;
    } else if (checkDamageFlags(19)) {
        ksys::gdt::setFlag_AssassinHideoutinKilled(true);
        damage = 9999;
    }

    const bool is_blow_off = f54 == 22;
    if (f50 == 9 && f54 == 22 && player->isFireResistantLevel3())
        return false;

    if (_22c > 0.0f && !checkDamageFlags(19)) {
        if (!player->m303()) {
            if (is_blow_off) {
                damage = 0;
            } else {
                switch (f54) {
                case 9:
                case 11:
                case 12:
                case 13:
                case 14:
                    damage = 0;
                    break;
                default:
                    if (f54 == 0 || f54 > 22)
                        break;
                    return false;
                }
            }
        }
    }

    return DamageManagerBase::addDamage(type, damage, df48, minDmg, f50, f54, f40);
}

bool DamageMgrPlayer::calcDrowningDamage(s32* damage, s32* f48, s32* min_damage, s32* f50, s32* f54,
                                         s32* f40) {
    auto* player = sead::DynamicCast<PlayerBase>(mActor);
    if (!player)
        return false;
    return false;
}

bool DamageMgrPlayer::shouldIgnoreAttackFrom(ksys::act::BaseProcLink* attacker) {
    if (DamageMgr::shouldIgnoreAttackFrom(attacker))
        return true;

    if (isSlowTimeMaybe()) {
        if (auto* player = sead::DynamicCast<PlayerBase>(mActor)) {
            ksys::act::BaseProcLink link;
            if (player->getSlowTimeRequesterLink(&link) && attacker->hasProc())
                return *attacker == link;
            return false;
        }
    }
    return false;
}

bool DamageMgrPlayer::shouldIgnoreImpulseDamage(ksys::act::BaseProcLink* attacker) {
    ksys::act::ActorLinkConstDataAccess accessor;
    auto* link = mActor->getImpulseBaseProcLink();
    ksys::act::acquireActor(link ? link : &ksys::act::getDummyBaseProcLink(), &accessor);
    return accessor.isMagneGrabbed();
}

void DamageMgrPlayer::applyBurnDamage(const StatusDamage& status_damage) {
    bool update_type = true;
    s32 reaction;
    if (status_damage.flags.isOn(StatusDamage::Critical)) {
        mDamageFlags.set(0x1000);
        reaction = 30;
    } else if (status_damage.flags.isOn(StatusDamage::Metamorphosis)) {
        reaction = 28;
    } else if (status_damage.attack_attr.isOn(4)) {
        reaction = 22;
    } else if (status_damage.flags.isOn(0x10)) {
        const auto* param = getActorDamageParam();
        if (param && param->mProofBurnAtSmallDamage.ref())
            reaction = 15;
        else
            reaction = -1;
    } else if (status_damage.attack_attr.isOn(2)) {
        reaction = 21;
    } else if (status_damage.attack_attr.isOn(1)) {
        reaction = 17;
    } else if (status_damage.flags.isOn(StatusDamage::Continuous)) {
        reaction = 0;
    } else {
        update_type = mDamageType == -1;
        reaction = status_damage.flags.isOn(0x40) ? -1 : 18;
    }

    const s32 damage = getStatusDamageAmount(status_damage);
    const s32 prev_f50 = mField_50;
    const s32 prev_type = update_type ? -1 : mDamageType;
    const bool applied = applyDamageOfType(
        Status, 5, status_damage.flags.isOn(StatusDamage::Attack), damage, 0, 0, 9, reaction, 0);
    if (!update_type) {
        mField_50 = prev_f50;
        mDamageType = prev_type;
    } else if (applied) {
        setStatusAttackInfo(status_damage);
    }
}

void DamageMgrPlayer::applyElectricDamage(const StatusDamage& status_damage) {
    if (!_231)
        DamageMgr::applyElectricDamage(status_damage);
}

bool DamageMgrPlayer::isIceBreakableByAtk() {
    auto* player = sead::DynamicCast<PlayerBase>(mActor);
    if (player && player->_cf0.isOn(0x100))
        return false;
    return DamageMgr::isIceBreakableByAtk();
}

void DamageMgrPlayer::DamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                                           ksys::act::DamageCallbackDataBase* data) {
    if (!mDamageManager)
        return;
    auto* actor = mDamageManager->mActor;
    if (!hasSensorAttackInfo(actor))
        return;
    auto* info = getSensorAttackInfo(actor, 0);
    if (info && info->hasAttackType(0x4000))
        *a1 = 0;
}

}  // namespace uking::act
