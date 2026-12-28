#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/Player/actPlayer.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/ksys.h"

namespace uking::act {

// 0x00000071025cb0e8
extern bool sIsRestartingAfterGameOverMaybe;

SEAD_SINGLETON_DISPOSER_IMPL(PlayerInfo)

PlayerInfo::PlayerInfo() = default;
PlayerInfo::~PlayerInfo() = default;

bool PlayerInfo::init() {
    return true;
}

void PlayerInfo::setAndAcquirePlayer(PlayerBase* player) {
    if (mPlayerActor)
        return;
    mPlayerActor = player;
    ksys::setPlayerLink(player);
    mPlayerLink.acquire(player, false);
}

void PlayerInfo::resetPlayer(PlayerBase* player) {
    if (mPlayerActor == player) {
        mPlayerActor = nullptr;
        ksys::setPlayerLink(nullptr);
    }
}

bool PlayerInfo::acquireHorse(ksys::act::BaseProc* horse) {
    return mHorseLink.acquire(horse, false);
}

void PlayerInfo::setHorseLink(const ksys::act::BaseProcLink& horse_link) {
    mHorseLink = horse_link;
}

PlayerBase* PlayerInfo::getPlayer() const {
    if (!mPlayerActor) {
        return nullptr;
    }
    ksys::act::BaseProcMgr::instance()->isAccessingProcSafe(mPlayerActor, nullptr);
    return mPlayerActor;
}

PlayerBase* PlayerInfo::getPlayer_() const {
    if (!mPlayerActor) {
        return nullptr;
    }
    ksys::act::BaseProcMgr::instance()->isAccessingProcSafe(mPlayerActor, nullptr);
    return mPlayerActor;
}

ksys::act::Actor* PlayerInfo::getRiddenHorse() const {
    auto* player = getPlayer();
    if (!player || !player->isRidingHorse())
        return nullptr;
    return sead::DynamicCast<ksys::act::Actor>(mHorseLink.getProc(nullptr, nullptr));
}

void PlayerInfo::setMaxLifeForPlayerActor(s32 max_heart) {
    if (mPlayerActor)
        static_cast<Player*>(mPlayerActor)->mMaxLife = max_heart;
}

s32 PlayerInfo::getMaxLifeFromPlayerActor() const {
    return mPlayerActor ? mPlayerActor->getMaxLife() : 0;
}

void PlayerInfo::setMaxHeartValue(s32 quarter_hearts) {
    ksys::gdt::setFlag_MaxHartValue(quarter_hearts);
    mMaxHeartValue = static_cast<f32>(quarter_hearts);
}

u32 PlayerInfo::getMaxHeartValue() const {
    // Return type is unsigned, but the conversion is signed
    return static_cast<s32>(mMaxHeartValue);
}

void PlayerInfo::updateMaxHeartValueFromGameData() {
    mMaxHeartValue = static_cast<f32>(ksys::gdt::getFlag_MaxHartValue());
}

void PlayerInfo::setLifeForPlayerActor(s32 life) {
    if (mPlayerActor) {
        *mPlayerActor->getLife() = life;
    }
}

s32 PlayerInfo::getLifeFromPlayerActor() const {
    if (!mPlayerActor) {
        return 0;
    }
    auto* life = mPlayerActor->getLife();
    return life ? *life : 1;
}

void PlayerInfo::updateCurrentHartFlagFromPlayerActor() {
    s32 life = getLifeFromPlayerActor();
    if (life > getMaxLifeFromPlayerActor()) {
        life = getMaxLifeFromPlayerActor();
        setLifeForPlayerActor(life);
    }
    ksys::gdt::setFlag_CurrentHart(life);
}

// NON_MATCHING: the original does not merge the two selects
void PlayerInfo::updateLifeAfterGameOver() {
    s32 life = ksys::gdt::getFlag_CurrentHart();
    if (sIsRestartingAfterGameOverMaybe)
        life = sead::Mathi::max(life, 12);
    setLifeForPlayerActor(life != 0 ? life : 1);
}

void PlayerInfo::resetLifeToBeforeSwordPull() {
    if (!mPlayerActor)
        return;

    if (getLifeFromPlayerActor() != mPlayerActor->getMaxLife())
        ui::startHeartGaugeLifeUpDemo();

    if (mExtraLifeBeforeSwordPull != 0.0f) {
        mPlayerActor->setExtraLife(mExtraLifeBeforeSwordPull, 0.0f);
        mPlayerActor->applyPendingStatusEffects();
    }
    setLifeForPlayerActor(mLifeBeforeSwordPull);
}

void PlayerInfo::saveLifeInfoForSwordPull() {
    if (!mPlayerActor)
        return;
    mLifeBeforeSwordPull = getLifeFromPlayerActor();
    mExtraLifeBeforeSwordPull = mPlayerActor->getExtraLife();
}

void PlayerInfo::recoverLife() {
    setLifeForPlayerActor(getMaxLifeFromPlayerActor());
}

void PlayerInfo::setStaminaCurrentMax(f32 max_stamina) {
    ksys::gdt::setFlag_StaminaCurrentMax(max_stamina);
    mStaminaCurrentMax = max_stamina;
}

f32 PlayerInfo::getStaminaCurrentMax() const {
    return mStaminaCurrentMax;
}

void PlayerInfo::updateStaminaCurrentMaxFromGameData() {
    mStaminaCurrentMax = ksys::gdt::getFlag_StaminaCurrentMax();
}

void PlayerInfo::setStaminaMax(f32 max_stamina) {
    ksys::gdt::setFlag_StaminaMax(max_stamina);
    mStaminaMax = max_stamina;
}

f32 PlayerInfo::getStaminaMax() const {
    return mStaminaMax;
}

void PlayerInfo::updateStaminaMaxFromGameData() {
    mStaminaMax = ksys::gdt::getFlag_StaminaMax();
}

void PlayerInfo::setMaxStaminaForPlayerActor(f32 max_stamina) {
    if (mPlayerActor)
        static_cast<Player*>(mPlayerActor)->mMaxStamina = max_stamina;
}

f32 PlayerInfo::getMaxStamina() const {
    return mPlayerActor ? static_cast<Player*>(mPlayerActor)->mMaxStamina : 0.0f;
}

void PlayerInfo::recoverStamina() {
    setStaminaCurrentMax(getMaxStamina());
}

void PlayerInfo::recoverCondition() {
    if (mPlayerActor)
        mPlayerActor->requestRecoverConditionMaybe();
}

PlayerBase* PlayerInfo::getPlayerUnchecked() {
    return mPlayerActor;
}

sead::Vector3f& PlayerInfo::getPlayerPos() {
    ksys::act::ActorLinkConstDataAccess accessor;

    ksys::act::acquireActor(&mPlayerLink, &accessor);
    accessor.debugLog(1, "getPlayerPos");
    return mPlayerPos;
}

sead::Vector3f& PlayerInfo::getPlayerPosForPostCalc() {
    ksys::act::ActorLinkConstDataAccess accessor;

    ksys::act::acquireActor(&mPlayerLink, &accessor);
    accessor.debugLog(0, "getPlayerPosForPostCalc");
    return mPlayerPosForPostCalc;
}

const sead::Vector3f& PlayerInfo::getPlayerM265() {
    if (!mPlayerActor)
        return sead::Vector3f::zero;
    return mPlayerActor->m265();
}

}  // namespace uking::act
