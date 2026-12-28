#include "Game/Actor/Damage/actPlayerDamageStatus.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/actHitInfo.h"
#include "Game/Actor/actSensorUtil.h"
#include "Game/gameConfig.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectPlayer.h"
#include "KingSystem/System/Timer.h"

namespace uking::act {

PlayerDamageStatus::PlayerDamageStatus(ksys::act::Actor* actor) : CommonDamageStatus(actor) {}

PlayerDamageStatus::~PlayerDamageStatus() {
    mShockTimer = 0.0f;
    mElectricInvalidTimer = 0.0f;
    mIceInvalidTimer = 0.0f;
}

inline PlayerBase* PlayerDamageStatus::getPlayer() const {
    return sead::DynamicCast<PlayerBase>(mActor);
}

inline void PlayerDamageStatus::startHot() {
    auto* player = getPlayer();
    if (!player || !player->hasActiveChemicalStatusEffect())
        mActiveStatuses.setBit(Hot);
}

inline void PlayerDamageStatus::startCold() {
    auto* player = getPlayer();
    if (!player || !player->hasActiveChemicalStatusEffect())
        mActiveStatuses.setBit(Cold);
}

inline void PlayerDamageStatus::startShock() {
    mShockTimer = mActor->getParam()->getRes().mGParamList->getPlayer()->mShockTime.ref();
    mActiveStatuses.setBit(Shock);
}

static void updateInvalidTimer(f32& timer) {
    if (timer > 0.0f)
        ksys::Timer::update(&timer, -1.0f);
}

static bool isInvalidTimerExpired(const f32& timer) {
    return timer <= 0.0f;
}

// NON_MATCHING: the address of the ice timer is computed earlier
void PlayerDamageStatus::updateStatus() {
    CommonDamageStatus::updateStatus();

    auto* player = getPlayer();
    if (!player || player->isEventActiveMaybe())
        return;

    updateTemperatureDamage();

    if (hasStatus(Shock)) {
        ksys::Timer::update(&mShockTimer, -1.0f);
        if (mShockTimer <= 0.0f)
            endStatus(Shock);
    }

    if (hasStatus(Electric))
        mElectricInvalidTimer = 60.0f;
    else
        updateInvalidTimer(mElectricInvalidTimer);

    if (!hasStatus(Ice)) {
        updateInvalidTimer(mIceInvalidTimer);
    } else {
        mIceInvalidTimer =
            mActor->getParam()->getRes().mGParamList->getPlayer()->mIceInvalidTime.ref();
    }
}

void PlayerDamageStatus::updateTemperatureDamage() {
    if (!hasAnyStatus(1 << Hot | 1 << Cold)) {
        mTemperatureDamage = 0.0f;
        return;
    }

    if (hasStatus(Cold)) {
        if (mTemperatureDamage >= 2.0f) {
            StatusDamage damage;
            damage.status = Cold;
            damage.damage = 2;
            damage.flags = StatusDamage::Continuous;
            requestDamage(damage);
            mTemperatureDamage = 0.0f;
        }
        if (!hasStatus(Ice))
            ksys::Timer::update(&mTemperatureDamage, getColdDamageRate());
    }

    if (hasStatus(Hot)) {
        if (mTemperatureDamage >= 2.0f) {
            StatusDamage damage;
            damage.status = Hot;
            damage.damage = 2;
            damage.flags = StatusDamage::Continuous;
            requestDamage(damage);
            mTemperatureDamage = 0.0f;
        }
        ksys::Timer::update(&mTemperatureDamage, getHeatDamageRate());
    }
}

void PlayerDamageStatus::startStatus(s32 type) {
    switch (type) {
    case Hot:
        startHot();
        break;
    case Cold:
        startCold();
        break;
    case Shock:
        startShock();
        break;
    default:
        CommonDamageStatus::startStatus(type);
        break;
    }
}

void PlayerDamageStatus::endStatus(s32 type) {
    switch (type) {
    case Hot:
        mActiveStatuses.resetBit(Hot);
        break;
    case Cold:
        mActiveStatuses.resetBit(Cold);
        break;
    case Shock:
        mActiveStatuses.resetBit(Shock);
        break;
    default:
        CommonDamageStatus::endStatus(type);
        break;
    }
}

void PlayerDamageStatus::startElectricShockStatus() {
    CommonDamageStatus::startElectricShockStatus();
}

void PlayerDamageStatus::startFrozenStatus() {
    CommonDamageStatus::startFrozenStatus();
}

void PlayerDamageStatus::checkStatusStartConditions() {
    CommonDamageStatus::checkStatusStartConditions();

    if (!getPlayer()->isEventActiveMaybe() && hasSensorAttackInfo(mActor)) {
        auto* attack_info = getSensorAttackInfo(mActor, 0);
        if (attack_info && attack_info->hasAttackType(0x400))
            startShock();
    }

    checkChemicalTemperatureStatus();
}

inline f32 PlayerDamageStatus::getColdTemperatureLimit() const {
    auto* player = getPlayer();
    return player ? player->getResistColdVal() : 0.0f;
}

inline f32 PlayerDamageStatus::getHotTemperatureLimit() const {
    auto* player = getPlayer();
    return player ? player->getHotTemperatureLimit() : 0.0f;
}

// NON_MATCHING: the address of the guard variable of the type info is not always reused
void PlayerDamageStatus::checkChemicalTemperatureStatus() {
    auto* player = getPlayer();
    auto* chemical = mActor->getChemicalStuff();
    if (!chemical || GameConfig::instance()->get80b() ||
        (player && player->isDyingOrRespawning())) {
        endStatus(Ice);
        endStatus(Hot);
        mTemperatureDamage = 0.0f;
        return;
    }

    const f32 temperature = chemical->getTemperatureMaybe();
    if (temperature < getColdTemperatureLimit())
        startCold();
    else
        endStatus(Cold);

    if (temperature > getHotTemperatureLimit()) {
        if (!hasStatus(Ice))
            startHot();
    } else {
        endStatus(Hot);
    }
}

bool PlayerDamageStatus::isStatusUpdateSuspended() {
    return getPlayer()->isEventActiveMaybe();
}

bool PlayerDamageStatus::hasTemperatureStatusMaybe() const {
    return hasAnyStatus(1 << Hot | 1 << Cold);
}

bool PlayerDamageStatus::hasContinuousDamageStatusMaybe() const {
    return hasAnyStatus(1 << Hot | 1 << Cold | 1 << Burn | 1 << PoisonBog | 1 << ColdWater |
                        1 << Lava);
}

bool PlayerDamageStatus::isOwnerInAir() {
    auto* player = getPlayer();
    return player && player->isInAir();
}

bool PlayerDamageStatus::hasLeftEnvironmentStatusSource() {
    if (CommonDamageStatus::hasLeftEnvironmentStatusSource())
        return true;

    auto* player = getPlayer();
    if (!player)
        return false;
    if (player->get1a0())
        return true;
    auto* object = player->getMapObject();
    if (object && object->getFlags0().isOn(ksys::map::Object::Flag0::_20000))
        return true;
    return false;
}

bool PlayerDamageStatus::canEndChemicalStatus(s32 type) {
    const bool can_end = CommonDamageStatus::canEndChemicalStatus(type);
    switch (type) {
    case Ice:
        return isInvalidTimerExpired(mIceInvalidTimer);
    case Electric:
        return isInvalidTimerExpired(mElectricInvalidTimer);
    default:
        return can_end;
    }
}

inline f32 PlayerDamageStatus::getTempDamage() const {
    auto* player = getPlayer();
    if (!player)
        return 0.0f;
    return player->getParam()->getRes().mGParamList->getPlayer()->mTempDamage.ref();
}

inline f32 PlayerDamageStatus::getColdTempDamageAdd() const {
    auto* player = getPlayer();
    if (!player)
        return 0.0f;
    return player->getParam()->getRes().mGParamList->getPlayer()->mColdTempDamageAdd.ref();
}

inline f32 PlayerDamageStatus::getHotTempDamageAdd() const {
    auto* player = getPlayer();
    if (!player)
        return 0.0f;
    return player->getParam()->getRes().mGParamList->getPlayer()->mHotTempDamageAdd.ref();
}

f32 PlayerDamageStatus::getColdDamageRate() {
    f32 damage;
    if (auto* chemical = mActor->getChemicalStuff()) {
        const f32 temperature = chemical->getTemperatureMaybe();
        damage = getTempDamage();
        const f32 diff = sead::Mathf::clampMin(getColdTemperatureLimit() - temperature, 0.0f);
        damage += diff * getColdTempDamageAdd();
    } else {
        damage = getTempDamage();
    }
    return damage / 30.0f;
}

f32 PlayerDamageStatus::getHeatDamageRate() {
    f32 damage;
    if (auto* chemical = mActor->getChemicalStuff()) {
        const f32 temperature = chemical->getTemperatureMaybe();
        damage = getTempDamage();
        const f32 diff = sead::Mathf::clampMin(temperature - getHotTemperatureLimit(), 0.0f);
        damage += diff * getHotTempDamageAdd();
    } else {
        damage = getTempDamage();
    }
    return damage / 30.0f;
}

}  // namespace uking::act
