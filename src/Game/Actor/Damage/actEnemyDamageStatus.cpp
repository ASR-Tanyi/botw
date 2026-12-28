#include "Game/Actor/Damage/actEnemyDamageStatus.h"
#include "Game/Actor/Damage/actChemicalAttackInfo.h"
#include "Game/Actor/Damage/actDamageMgr.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actHitInfo.h"
#include "Game/Actor/actSensorUtil.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/System/physContactMgr.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/World/worldChemicalMgr.h"
#include "KingSystem/World/worldManager.h"
#include "KingSystem/World/worldWeatherMgr.h"

namespace uking::act {

/// The time during which an actor stays cursed after it has touched grudge.
constexpr f32 cCurseTime = 60.0f;

bool EnemyDamageStatus::init() {
    return true;
}

void EnemyDamageStatus::reset() {
    mIsHeavySnowDisabled = false;
    mActiveStatuses.makeAllZero();
}

void EnemyDamageStatus::updateStatus() {
    if (isWorldChemicalFlag10SetMaybe())
        return;

    updateChemicalStatus();
    updateWaterEnvironmentStatus();
    updateGrudgeContactStatus();
    updateWeatherStatus();
    updateWaterEnvironmentStatusTimer();
    updateGrudgeStatusTimer();
    updateWeatherStatusTimer();
}

inline void EnemyDamageStatus::startBurn() {
    if (!canDieFromBurn())
        return;

    StatusDamage damage;
    damage.status = Burn;
    damage.damage = mActor->getMaxLife();
    if (isMetamorBurnout())
        damage.flags = StatusDamage::Metamorphosis;
    requestDamage(damage);
    mActiveStatuses.setBit(Burn);
}

inline void EnemyDamageStatus::startIce() {
    if (!canDieFromIce())
        return;

    StatusDamage damage;
    damage.status = Ice;
    damage.damage = mActor->getMaxLife();
    if (isMetamorIce())
        damage.flags = StatusDamage::Metamorphosis;
    requestDamage(damage);
    mActiveStatuses.setBit(Ice);
}

inline void EnemyDamageStatus::startHeavySnow() {
    if (!canFreezeInHeavySnow())
        return;
    mHeavySnowTimer = getHeavySnowColdTime();
    mActiveStatuses.setBit(Cold);
}

inline void EnemyDamageStatus::startColdWater() {
    if (!canFreezeInColdWater())
        return;
    mEnvironmentDamageTimer = getColdWaterFrozenTime();
    mActiveStatuses.setBit(ColdWater);
}

inline void EnemyDamageStatus::startHotWater() {
    if (!canBoilInHotWater())
        return;
    mEnvironmentDamageTimer = getHotWaterBoiledTime();
    mActiveStatuses.setBit(HotWater);
}

inline void EnemyDamageStatus::startCurse() {
    mCurseDamageTimer = getCurseInterval();
    mActiveStatuses.setBit(Curse);
    const s32 amount = getCurseDamage();
    if (amount > 0) {
        StatusDamage damage;
        damage.status = Curse;
        damage.damage = amount;
        requestDamage(damage);
    }
}

void EnemyDamageStatus::updateChemicalStatus() {
    auto* actor = mActor;
    auto* chemical = actor->getChemicalStuff();
    if (!chemical)
        return;

    if (canDieFromBurn() && !hasStatus(Burn)) {
        if (chemical->getC0() == 3) {
            startBurn();
        } else if (isMetamorFromTg()) {
            auto* damage_mgr = sead::DynamicCast<DamageMgr>(actor->getDamageMgr());
            const s32 attack_info_idx = damage_mgr ? damage_mgr->getAttackInfoIdx() : -1;
            if (attack_info_idx >= 0 && getNumSensorAttackInfo(actor) > attack_info_idx) {
                auto* life = actor->getLife();
                const s32 current_life = life ? *life : 1;
                if (current_life <= s32(damage_mgr->getDamage())) {
                    auto* attack_info = getSensorAttackInfo(actor, damage_mgr->getAttackInfoIdx());
                    ChemicalAttackOptions options;
                    options.force_effective = false;
                    options.ignore_flags_maybe = true;
                    options.is_shield_conductive = false;
                    ChemicalAttackInfo info;
                    if (getAttackChemicalElementInfo(&info, chemical, attack_info, &options) &&
                        info.status == Burn) {
                        startBurn();
                    }
                }
            }
        }
    }

    if (canDieFromIce() && !hasStatus(Ice) && chemical->getC0() == 1)
        startIce();

    if (canDieFromElectricity() && !hasStatus(Electric) && chemical->get1bc() > 0.0f)
        startElectric();
}

void EnemyDamageStatus::updateWaterEnvironmentStatus() {
    if (!mActor->get68f() &&
        !hasAnyStatus(1 << PoisonBog | 1 << ColdWater | 1 << HotWater | 1 << Lava)) {
        return;
    }

    if (isInWaterIce(mActor)) {
        if (canFreezeInColdWater() && !hasStatus(ColdWater)) {
            endEnvironmentStatuses();
            startColdWater();
        }
    } else if (isInWaterHot(mActor)) {
        if (canBoilInHotWater() && !hasStatus(HotWater)) {
            endEnvironmentStatuses();
            startHotWater();
        }
    } else if (isLavaAffect() && isInLava()) {
        if (!hasStatus(Lava)) {
            endEnvironmentStatuses();
            startLava();
        } else if (isInDeepLava()) {
            applyLavaDeepDamage();
        }
    } else {
        endEnvironmentStatuses();
    }
}

void EnemyDamageStatus::updateGrudgeContactStatus() {
    if (isTouchingGrudge()) {
        if (isCurseAffect() && !hasStatus(Curse)) {
            endCurseStatus();
            startCurse();
        }
        mCurseTimer = cCurseTime;
    } else if (mCurseTimer > 0.0f) {
        ksys::Timer::update(&mCurseTimer, -1.0f);
    } else {
        endCurseStatus();
    }
    mDamageFieldReceiver.reset();
}

static bool isHeavySnowMaybe() {
    auto* world = ksys::world::Manager::instance();
    if (!world || !world->getWeatherMgr())
        return false;

    const auto weather = world->getWeatherMgr()->getWeather();
    if (u8(weather) >= ksys::world::NumWeatherTypes)
        return false;
    return weather == ksys::world::WeatherType::HeavySnow ||
           u8(world->getTempExtreme()) == u8(ksys::world::Manager::TemperatureExtreme::Cold);
}

void EnemyDamageStatus::updateWeatherStatus() {
    if (isHeavySnowMaybe() && !mIsHeavySnowDisabled) {
        auto* chemical = mActor->getChemicalStuff();
        if (!chemical || (chemical->getC0() != 2 && !chemical->isOnFire())) {
            if (!hasStatus(Cold) && canFreezeInHeavySnow())
                startHeavySnow();
            return;
        }
    }

    if (hasStatus(Cold))
        endStatus(Cold);
}

void EnemyDamageStatus::updateWaterEnvironmentStatusTimer() {
    if (!hasAnyStatus(1 << PoisonBog | 1 << ColdWater | 1 << HotWater | 1 << Lava))
        return;
    if (mEnvironmentDamageTimer < 0.0f)
        return;

    ksys::Timer::update(&mEnvironmentDamageTimer, -1.0f);
    if (!(mEnvironmentDamageTimer <= 0.0f))
        return;

    if (hasStatus(ColdWater)) {
        startIce();
    } else if (hasStatus(HotWater)) {
        StatusDamage damage;
        damage.status = HotWater;
        damage.damage = mActor->getMaxLife();
        damage.flags = StatusDamage::Metamorphosis;
        requestDamage(damage);
    } else if (hasStatus(Lava)) {
        const s32 amount = getLavaDamage();
        if (amount > 0) {
            StatusDamage damage;
            damage.status = Lava;
            damage.damage = amount;
            damage.flags = StatusDamage::Continuous;
            requestDamage(damage);
        }
        mEnvironmentDamageTimer = getLavaDamageInterval();
    }
}

void EnemyDamageStatus::updateGrudgeStatusTimer() {
    if (!hasStatus(Curse) || mCurseDamageTimer < 0.0f || mCurseTimer < cCurseTime)
        return;

    ksys::Timer::update(&mCurseDamageTimer, -1.0f);
    if (!(mCurseDamageTimer < 0.0f))
        return;

    if (hasStatus(Curse)) {
        const s32 amount = getCurseContinuousDamage();
        if (amount > 0) {
            StatusDamage damage;
            damage.status = Curse;
            damage.damage = amount;
            damage.flags = StatusDamage::Continuous;
            requestDamage(damage);
        }
        mCurseDamageTimer = getCurseInterval();
    }
}

void EnemyDamageStatus::updateWeatherStatusTimer() {
    if (!hasStatus(Cold) || mHeavySnowTimer < 0.0f)
        return;

    ksys::Timer::update(&mHeavySnowTimer, -1.0f);
    if (!(mHeavySnowTimer <= 0.0f))
        return;

    startIce();
}

void EnemyDamageStatus::startStatus(s32 type) {
    switch (type) {
    case Cold:
        if (canFreezeInHeavySnow())
            startHeavySnow();
        break;
    case Burn:
        if (canDieFromBurn())
            startBurn();
        break;
    case Ice:
        if (canDieFromIce())
            startIce();
        break;
    case Electric:
        if (canDieFromElectricity())
            startElectric();
        break;
    case ColdWater:
        if (canFreezeInColdWater())
            startColdWater();
        break;
    case HotWater:
        if (canBoilInHotWater())
            startHotWater();
        break;
    case Lava:
        if (isLavaAffect())
            startLava();
        break;
    case Curse:
        if (isCurseAffect())
            startCurse();
        break;
    default:
        break;
    }
}

void EnemyDamageStatus::startElectric() {
    auto* actor = mActor;
    if (!canDieFromElectricity())
        return;

    if (auto* chemical = actor->getChemicalStuff())
        chemical->sub_7100D945BC(chemical->sub_7100D945AC(), 1.0f, 1.0f);

    StatusDamage damage;
    damage.status = Electric;
    damage.damage = mActor->getMaxLife();
    if (isMetamorElectric())
        damage.flags = StatusDamage::Metamorphosis;
    requestDamage(damage);
    mActiveStatuses.setBit(Electric);
}

void EnemyDamageStatus::startLava() {
    mEnvironmentDamageTimer = getLavaDamageInterval();
    mActiveStatuses.setBit(Lava);
    if (!isInDeepLava()) {
        if (mEnvironmentDamageTimer >= 0.0f)
            mEnvironmentDamageTimer = 3.0f;
    } else {
        applyLavaDeepDamage();
    }
}

void EnemyDamageStatus::endStatus(s32 type) {
    mActiveStatuses.resetBit(type);
}

void EnemyDamageStatus::updateFromActor() {
    DamageStatus::updateFromActor();
}

bool EnemyDamageStatus::isTouchingGrudge() {
    if (mActor->get68f() && mActor->get6fc() == ksys::phys::Material::Grudge)
        return true;

    if (auto* controller = mActor->getCharacterController()) {
        if (auto* contacts = controller->getContactPointInfo()) {
            for (const auto* point : *contacts) {
                if (point->material_mask_b.getMaterial() == ksys::phys::Material::Grudge)
                    return true;
            }
        }
    }

    if (mDamageFieldReceiver.isReceived()) {
        return mDamageFieldReceiver.mFieldType == 0 || mDamageFieldReceiver.mFieldType == 1;
    }
    return false;
}

void EnemyDamageStatus::setChemicalImmune(bool immune) {
    auto* chemical = mActor->getChemicalStuff();
    if (!chemical)
        return;
    if (immune)
        chemical->sub_7100D8EEE0();
    chemical->setIgniteDisabledMaybe(immune);
    chemical->setFreezeDisabledMaybe(immune);
    chemical->setElectricityDisabledMaybe(immune);
    chemical->sub_7100D90F60(immune);
}

bool EnemyDamageStatus::receiveMessage(const ksys::Message& message) {
    return mDamageFieldReceiver.receive(message);
}

}  // namespace uking::act
