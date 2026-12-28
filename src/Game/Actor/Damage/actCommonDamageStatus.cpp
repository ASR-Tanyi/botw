#include "Game/Actor/Damage/actCommonDamageStatus.h"
#include "Game/Actor/Damage/actChemicalAttackInfo.h"
#include "Game/Actor/Damage/actDamageMgr.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actCombatActor.h"
#include "Game/Actor/actHitInfo.h"
#include "Game/Actor/actSensorUtil.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/ActorSystem/actGlobalParameter.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/System/physContactMgr.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Physics/physMaterialMask.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGlobal.h"
#include "KingSystem/System/Timer.h"

namespace uking::act {

/// The time during which an actor stays cursed after it has touched grudge.
constexpr f32 cCurseTime = 60.0f;

CommonDamageStatus::CommonDamageStatus(ksys::act::Actor* actor) : DamageStatus(actor) {}

CommonDamageStatus::~CommonDamageStatus() = default;

bool CommonDamageStatus::init() {
    return true;
}

void CommonDamageStatus::reset() {
    mActiveStatuses.makeAllZero();
    mEndedChemicalStatuses.makeAllZero();
    if (auto* chemical = mActor->getChemicalStuff()) {
        chemical->setFreezeDisabledMaybe(false);
        chemical->setIgniteDisabledMaybe(false);
        chemical->setElectricityDisabledMaybe(false);
    }
    mImmuneFlags.makeAllZero();
    mDamageRates.fill(1.0f);
    mBurnLevel = 0;
}

void CommonDamageStatus::updateStatus() {
    checkStatusStartConditions();
    updateFireIceElectricStatusTimers();
    updateEnvironmentStatusDamage();
    updateCurseContinuousDamage();
}

inline s32 CommonDamageStatus::getParamDamage(s32 status) const {
    switch (status) {
    case Burn:
        return getBurnDamage();
    case Ice:
        return getIceDamage();
    case Electric:
        return getElectricDamage();
    default:
        return 0;
    }
}

inline bool CommonDamageStatus::getAttackDamage(s32 status, s32* damage, sead::BitFlag32* attr,
                                                s32* attack_info_idx) {
    ChemicalAttackInfo info;
    if (!checkCanApplyChemicalStatus(&info) || info.status != status || !info.has_damage)
        return false;

    getParamDamage(status);
    if (info.result == ChemicalAttackInfo::Result::Ineffective)
        *damage = 0;
    else
        *damage = s32(f32(info.power) * mDamageRates[status]);
    *attr = info.attack_attr;
    *attack_info_idx = info.attack_info_idx;
    return true;
}

// NON_MATCHING: the check for burning actors is compiled differently
void CommonDamageStatus::updateFireIceElectricStatusTimers() {
    if (!hasAnyStatus(1 << Burn | 1 << Ice | 1 << Electric | 1 << Wet))
        return;

    auto* actor = mActor;

    if (hasStatus(Burn)) {
        auto* chemical = actor->getChemicalStuff();
        const s32 interval = getBurnDamageInterval();
        s32 attack_damage = 0;
        sead::BitFlag32 attack_attr;
        s32 attack_info_idx = -1;
        const bool is_attacked =
            getAttackDamage(Burn, &attack_damage, &attack_attr, &attack_info_idx);

        if (!is_attacked && !(chemical && interval > 0 && chemical->isOnFire())) {
            ksys::Timer::update(&mBurnTimer, -1.0f);
            mBurnDamageTimer = interval;
            if (mBurnTimer <= 0.0f)
                endStatus(Burn);
        } else {
            ksys::Timer::update(&mBurnDamageTimer, -1.0f);
            mBurnTimer = getBurnTime();

            if (is_attacked) {
                StatusDamage damage;
                damage.status = Burn;
                damage.damage = attack_damage;
                if (interval > 0 && mBurnDamageTimer <= 0.0f) {
                    damage.damage += getBurnContinuousDamage();
                    mBurnDamageTimer = interval;
                }
                if (isBurnCritical())
                    damage.flags.set(StatusDamage::Critical);
                damage.flags.set(StatusDamage::Attack);
                damage.attack_attr = attack_attr;
                damage.attack_info_idx = attack_info_idx;
                requestDamage(damage);
            } else if (mBurnDamageTimer <= 0.0f) {
                StatusDamage damage;
                damage.status = Burn;
                damage.damage = getBurnContinuousDamage();
                damage.flags = StatusDamage::Continuous;
                requestDamage(damage);
                mBurnDamageTimer = interval;
            }
        }
    }

    if (hasStatus(Ice)) {
        auto* chemical = actor->getChemicalStuff();
        if (isImmune(Ice)) {
            mIceTimer = 0.0f;
        } else {
            f32 speed = 1.0f;
            if (isInWaterHot(actor) ||
                (chemical && (chemical->isOnFire() || chemical->sub_7100D914C0() > 0))) {
                auto* global = ksys::act::GlobalParameter::instance();
                if (global && global->getGlobalParam())
                    speed = global->getGlobalParam()->mIceMeltSpeedOnContactFire.ref();
            }
            ksys::Timer::update(&mIceTimer, -(speed * mIceTimerRate));
        }

        if (mIceTimer <= 0.0f)
            endStatus(Ice);
    }

    if (hasStatus(Electric)) {
        s32 attack_damage;
        sead::BitFlag32 attack_attr;
        s32 attack_info_idx;
        if (getAttackDamage(Electric, &attack_damage, &attack_attr, &attack_info_idx)) {
            StatusDamage damage;
            damage.status = Electric;
            damage.damage = attack_damage;
            damage.attack_attr = attack_attr;
            damage.flags = StatusDamage::Attack;
            damage.attack_info_idx = attack_info_idx;
            requestDamage(damage);
        }

        ksys::Timer::update(&mElectricTimer, -1.0f);
        if (mElectricTimer <= 0.0f)
            endStatus(Electric);
    }
}

void CommonDamageStatus::updateEnvironmentStatusDamage() {
    if (!hasAnyStatus(1 << PoisonBog | 1 << ColdWater | 1 << HotWater | 1 << Lava))
        return;

    if (mEnvironmentDamageTimer < 0.0f || hasLeftEnvironmentStatusSource())
        return;

    f32 rate = -1.0f;
    if (hasStatus(ColdWater))
        rate = -getColdWaterDamageIntervalRate();
    else if (hasStatus(HotWater))
        rate = -getHotWaterHealIntervalRate();
    ksys::Timer::update(&mEnvironmentDamageTimer, rate);
    if (!(mEnvironmentDamageTimer < 0.0f))
        return;

    if (hasStatus(PoisonBog)) {
        const s32 amount = getPoisonBogDamage();
        if (amount > 0) {
            StatusDamage damage;
            damage.status = PoisonBog;
            damage.damage = amount;
            damage.flags = StatusDamage::Continuous;
            requestDamage(damage);
        }
        mEnvironmentDamageTimer = getPoisonBogDamageInterval();
    } else if (hasStatus(ColdWater)) {
        const s32 amount = getColdWaterDamage();
        if (amount > 0) {
            StatusDamage damage;
            damage.status = ColdWater;
            damage.damage = amount;
            damage.flags = StatusDamage::Continuous;
            requestDamage(damage);
        }
        mEnvironmentDamageTimer = getColdWaterDamageInterval();
    } else if (hasStatus(HotWater)) {
        const s32 amount = getHotWaterHeal();
        if (amount > 0) {
            auto* life = mActor->getLife();
            const s32 current_life = life ? *life : 1;
            if (current_life < mActor->getMaxLife()) {
                ksys::xlink::xlinkSearchAndEmit(mActor, "HotSpringRecovery",
                                                ksys::xlink::LinkType::Both, nullptr);
            }
            addLifeClamped(amount);
        }
        mEnvironmentDamageTimer = getHotWaterHealInterval();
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

void CommonDamageStatus::updateCurseContinuousDamage() {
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

inline bool CommonDamageStatus::isInPoisonWater() const {
    auto* actor = mActor;
    return actor->get68f() && int(actor->getWaterMaterialMaybe()) == ksys::phys::Material::Water &&
           ksys::phys::MaterialMask::getSubMaterialName(
               ksys::phys::Material::Water, actor->getWaterSubMaterialMaybe()) == "Water_Poison";
}

inline bool CommonDamageStatus::isInColdWater() const {
    if (!isInWaterIce(mActor))
        return false;
    const auto* param = getDamageParam();
    return param && mActor->getWaterDepthMaybe() > param->mColdWaterDamageStartDepth.ref();
}

inline bool CommonDamageStatus::isInHotWater() const {
    if (!isInWaterHot(mActor))
        return false;
    const auto* param = getDamageParam();
    return param && mActor->getWaterDepthMaybe() > param->mHotWaterHealStartDepth.ref();
}

inline bool CommonDamageStatus::isInLava() const {
    auto* actor = mActor;
    return actor->get68f() && int(actor->getWaterMaterialMaybe()) == ksys::phys::Material::Lava;
}

inline bool CommonDamageStatus::isInDeepLava() const {
    auto* actor = mActor;
    if (!isInLava())
        return false;
    const auto* param = getDamageParam();
    if (!param)
        return false;
    const f32 deep_depth = param->mLavaDeepDepth.ref();
    return deep_depth >= 0.0f && actor->getWaterDepthMaybe() >= deep_depth;
}

static f32 calcWaterIntervalRate(ksys::act::Actor* actor, s32 interval_deep, s32 interval,
                                 const f32& start_depth, const f32& deep_depth) {
    if (interval_deep < 0)
        return interval < 0 ? 0.0f : 1.0f;
    if (interval_deep == 0)
        return 1.0f;
    if (deep_depth <= 0.0f)
        return 1.0f;
    const f32 range = deep_depth - start_depth;
    if (range <= 0.0f)
        return interval_deep;
    const f32 depth = sead::Mathf::clampMin(actor->getWaterDepthMaybe() - start_depth, 0.0f);
    return (f32(interval / interval_deep) - 1.0f) * (depth / range) + 1.0f;
}

f32 CommonDamageStatus::getColdWaterDamageIntervalRate() {
    auto* actor = mActor;
    const auto* param = getDamageParam();
    if (!param || !isInColdWater() || hasStatus(Ice))
        return 0.0f;

    return calcWaterIntervalRate(
        actor, param->mColdWaterDamageIntervalDeep.ref(), param->mColdWaterDamageInterval.ref(),
        param->mColdWaterDamageStartDepth.ref(), param->mColdWaterDamageDeepDepth.ref());
}

f32 CommonDamageStatus::getHotWaterHealIntervalRate() {
    auto* actor = mActor;
    const auto* param = getDamageParam();
    if (!param || !isInHotWater() || hasStatus(Ice))
        return 0.0f;

    return calcWaterIntervalRate(
        actor, param->mHotWaterHealIntervalDeep.ref(), param->mHotWaterHealInterval.ref(),
        param->mHotWaterHealStartDepth.ref(), param->mHotWaterHealDeepDepth.ref());
}

bool CommonDamageStatus::hasLeftEnvironmentStatusSource() {
    if (!isOwnerInAir())
        return false;
    if (hasStatus(PoisonBog))
        return !isInPoisonWater();
    if (hasStatus(ColdWater))
        return !isInColdWater();
    if (hasStatus(Lava))
        return !isInLava();
    return false;
}

inline void CommonDamageStatus::startPoisonBog() {
    mEnvironmentDamageTimer = getPoisonBogDamageInterval();
    mActiveStatuses.setBit(PoisonBog);
}

inline void CommonDamageStatus::startColdWater() {
    mEnvironmentDamageTimer = getColdWaterDamageInterval();
    mActiveStatuses.setBit(ColdWater);
}

inline void CommonDamageStatus::startHotWater() {
    mEnvironmentDamageTimer = getHotWaterHealInterval();
    if (isHotWaterChemCrit()) {
        StatusDamage damage;
        damage.status = HotWater;
        damage.damage = 0;
        damage.flags = StatusDamage::Critical;
        requestDamage(damage);
    }
    mActiveStatuses.setBit(HotWater);
}

inline void CommonDamageStatus::startCurse() {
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

void CommonDamageStatus::startStatus(s32 type) {
    switch (type) {
    case Burn:
        if (canStartBurn()) {
            auto* chemical = mActor->getChemicalStuff();
            if (chemical && chemical->getC0() != 2)
                chemical->ignite(0, 2, 0, true, 0);
            startBurn(false);
        }
        break;
    case Ice:
        if (canStartIce()) {
            auto* chemical = mActor->getChemicalStuff();
            if (chemical && chemical->getC0() != 1)
                chemical->freeze();
            startFrozenStatus();
        }
        break;
    case Electric:
        if (canStartElectric())
            startElectricShockStatus();
        break;
    case Wet:
        if (isWetAffect())
            startWet();
        break;
    case PoisonBog:
        if (isPoisonBogAffect())
            startPoisonBog();
        break;
    case ColdWater:
        if (isColdWaterAffect())
            startColdWater();
        break;
    case HotWater:
        if (isHotWaterHealAffect())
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

bool CommonDamageStatus::canStartBurn() {
    return !isStatusTypeDisabled(Burn) && isBurnable();
}

void CommonDamageStatus::startBurn(bool a1) {
    auto* actor = mActor;
    if (!canStartBurn())
        return;

    auto* chemical = actor->getChemicalStuff();
    mBurnLevel = chemical && chemical->getC0() == 2 ? chemical->get182() : 3;

    if (isBurnCritical()) {
        StatusDamage damage;
        damage.status = Burn;
        damage.damage = actor->getMaxLife();
        damage.flags = StatusDamage::Critical;
        requestDamage(damage);
    } else {
        mBurnTimer = getBurnTime();
        if (!hasStatus(Burn))
            mBurnDamageTimer = getBurnDamageInterval();

        s32 attack_damage;
        sead::BitFlag32 attack_attr;
        s32 attack_info_idx;
        if (!getAttackDamage(Burn, &attack_damage, &attack_attr, &attack_info_idx)) {
            const s32 amount = getBurnDamage();
            if (amount > 0) {
                StatusDamage damage;
                damage.status = Burn;
                damage.damage = amount;
                if (isBurnCritical())
                    damage.flags.set(StatusDamage::Critical);
                if (a1)
                    damage.flags.set(0x40);
                requestDamage(damage);
            }
        }
    }

    mActiveStatuses.setBit(Burn);
}

inline s32 CommonDamageStatus::getWetDamage() const {
    auto* actor = mActor;
    return getDamageParam() ? actor->getMaxLife() : 0;
}

void CommonDamageStatus::startWet() {
    if (!isWetAffect())
        return;

    if (getWetDamage() > 0) {
        StatusDamage damage;
        damage.status = Wet;
        damage.damage = getWetDamage();
        if (isWetAffect())
            damage.flags = StatusDamage::Critical;
        requestDamage(damage);
    }
    mActiveStatuses.setBit(Wet);
}

inline void CommonDamageStatus::applyLavaDeepDamage() {
    if (!mActor->getDamageMgr())
        return;
    StatusDamage damage;
    damage.status = Lava;
    damage.damage = getLavaDeepDamage();
    damage.flags = StatusDamage::DeepLava;
    requestDamage(damage);
}

void CommonDamageStatus::startLava() {
    mEnvironmentDamageTimer = getLavaDamageInterval();
    mActiveStatuses.setBit(Lava);
    if (!isInDeepLava()) {
        if (mEnvironmentDamageTimer >= 0.0f)
            mEnvironmentDamageTimer = 3.0f;
    } else {
        applyLavaDeepDamage();
    }
}

void CommonDamageStatus::endStatus(s32 type) {
    auto* actor = mActor;
    switch (type) {
    case Burn:
        if (hasStatus(Burn)) {
            auto* chemical = actor->getChemicalStuff();
            if (chemical && chemical->getC0() == 2) {
                mEndedChemicalStatuses.setBit(Burn);
                chemical->sub_7100D90B78();
                chemical->setIgniteDisabledMaybe(true);
                mBurnLevel = 0;
            }
        }
        break;
    case Ice:
        if (hasStatus(Ice)) {
            ksys::xlink::xlinkSearchAndEmit(actor, "Frozen_End", ksys::xlink::LinkType::Both,
                                            nullptr);
            mIceHandles.fade();
            auto* chemical = actor->getChemicalStuff();
            if (chemical && chemical->getC0() == 1) {
                mEndedChemicalStatuses.setBit(Ice);
                chemical->sub_7100D8EEE0();
                chemical->setFreezeDisabledMaybe(true);
                mHasIceEnded = true;
            }
        }
        break;
    case Electric:
        if (hasStatus(Electric)) {
            auto* chemical = actor->getChemicalStuff();
            if (chemical && chemical->getVoltage() > 0.0f) {
                mEndedChemicalStatuses.setBit(Electric);
                chemical->setElectricityDisabledMaybe(true);
            }
            if (mElectricHandles.isActive())
                mElectricHandles.fade();
        }
        break;
    case Wet:
        if (hasStatus(Wet)) {
            if (auto* chemical = actor->getChemicalStuff())
                chemical->set190(0.0f);
        }
        break;
    default:
        break;
    }
    mActiveStatuses.resetBit(type);
}

void CommonDamageStatus::startFrozenStatus() {
    if (!canStartIce())
        return;

    mIceTimer = getIceTime();

    s32 amount;
    sead::BitFlag32 attack_attr;
    s32 attack_info_idx = -1;
    const bool is_attacked = getAttackDamage(Ice, &amount, &attack_attr, &attack_info_idx);
    if (!is_attacked)
        amount = getIceDamage();

    if (amount > 0) {
        StatusDamage damage;
        damage.status = Ice;
        damage.damage = amount;
        if (isIceCritical())
            damage.flags.set(StatusDamage::Critical);
        if (is_attacked) {
            damage.flags.set(StatusDamage::Attack);
            damage.attack_attr = attack_attr;
            damage.attack_info_idx = attack_info_idx;
        }
        requestDamage(damage);
    }

    if (!mIceHandles.isActive()) {
        ksys::xlink::xlinkSearchAndEmit(mActor, "Frozen_Start", ksys::xlink::LinkType::Both,
                                        &mIceHandles);
        ksys::xlink::xlinkSearchAndEmit(mActor, "Frozen", ksys::xlink::LinkType::Both,
                                        &mIceHandles);
    }
    mActiveStatuses.setBit(Ice);
}

void CommonDamageStatus::startElectricShockStatus() {
    auto* actor = mActor;
    if (!canStartElectric())
        return;

    if (auto* chemical = actor->getChemicalStuff())
        chemical->sub_7100D945BC(chemical->sub_7100D945AC(), 1.0f, 1.0f);

    if (!mFlags.isOn(8)) {
        s32 attack_damage;
        sead::BitFlag32 attack_attr;
        s32 attack_info_idx;
        if (!getAttackDamage(Electric, &attack_damage, &attack_attr, &attack_info_idx)) {
            const s32 amount = getElectricDamage();
            if (amount > 0) {
                StatusDamage damage;
                damage.status = Electric;
                damage.damage = amount;
                requestDamage(damage);
            }
        }
    }

    if (!mElectricHandles.isActive()) {
        ksys::xlink::xlinkSearchAndEmit(mActor, "ElectricShock", ksys::xlink::LinkType::Both,
                                        &mElectricHandles);
    }
    mEndedChemicalStatuses.setBit(Electric);
    mElectricTimer = getElectricTime();
    mActiveStatuses.setBit(Electric);
}

void CommonDamageStatus::startGerudoHeroElectricShock() {
    if (mImmuneFlags.isOn(ImmuneFlag_GerudoHero) || !isGerudoHeroAffect())
        return;

    const s32 time = getGerudoHeroTime();
    const s32 amount = getGerudoHeroDamage();
    if (time <= 0) {
        StatusDamage damage;
        damage.status = Electric;
        damage.damage = amount;
        damage.attack_attr = 4;
        damage.flags = 0x180;
        requestDamage(damage);
    } else {
        if (!mElectricHandles.isActive()) {
            ksys::xlink::xlinkSearchAndEmit(mActor, "ElectricShock", ksys::xlink::LinkType::Both,
                                            &mElectricHandles);
        }
        StatusDamage damage;
        damage.status = Electric;
        damage.damage = amount;
        damage.flags = 0x100;
        requestDamage(damage);
        mEndedChemicalStatuses.setBit(Electric);
        mElectricTimer = time;
        mActiveStatuses.setBit(Electric);
    }
}

void CommonDamageStatus::checkStatusStartConditions() {
    calcChemicalStatus();
    checkEnvironmentStatusStart();
    checkCurseStatus();
    if (mGerudoHeroReceiver.isReceived())
        startGerudoHeroElectricShock();
    mGerudoHeroReceiver.reset();
}

inline bool CommonDamageStatus::isElementActive(s32 element) const {
    auto* chemical = mActor->getChemicalStuff();
    if (!chemical)
        return false;
    if (chemical->getFlagsC().isOn(1) && chemical->getC0() == element)
        return true;
    return mFlags.isOn(0x20) && chemical->getC0() == element;
}

inline void CommonDamageStatus::requestAttackDamage(s32 status) {
    s32 attack_damage;
    sead::BitFlag32 attack_attr;
    s32 attack_info_idx;
    if (getAttackDamage(status, &attack_damage, &attack_attr, &attack_info_idx)) {
        StatusDamage damage;
        damage.status = status;
        damage.damage = attack_damage;
        damage.attack_attr = attack_attr;
        damage.flags = StatusDamage::Attack | 0x10;
        damage.attack_info_idx = attack_info_idx;
        requestDamage(damage);
    }
}

inline bool CommonDamageStatus::isElectrified() const {
    auto* chemical = mActor->getChemicalStuff();
    if (!chemical)
        return false;
    if (chemical->get1bc() > 0.0f || mFlags.isOn(8))
        return true;
    if (!mFlags.isOn(0x10))
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    getEquippedShieldOrSelfAccess(&accessor, mActor);
    if (accessor.hasProc() && accessor.getChemical1bc() > 0.0f)
        return true;
    return false;
}

// NON_MATCHING: the destruction of the accessor in isElectrified is compiled differently
void CommonDamageStatus::calcChemicalStatus() {
    auto* actor = mActor;
    auto* chemical = actor->getChemicalStuff();
    if (!chemical)
        return;

    if (hasStatus(Burn)) {
        if (chemical->getC0() != 2 && !mFlags.isOn(4))
            endStatus(Burn);
    } else {
        const bool has_ended = mEndedChemicalStatuses.isOnBit(Burn);
        const bool is_immune = isImmune(Burn);
        if (!has_ended) {
            if (is_immune) {
                mEndedChemicalStatuses.setBit(Burn);
                chemical->setIgniteDisabledMaybe(true);
            } else if (isStatusTypeDisabled(Burn)) {
                chemical->setIgniteDisabledMaybe(true);
            } else {
                chemical->setIgniteDisabledMaybe(false);
            }
        } else if (!is_immune && canEndChemicalStatus(Burn)) {
            mEndedChemicalStatuses.resetBit(Burn);
            if (!isStatusTypeDisabled(Burn))
                chemical->setIgniteDisabledMaybe(false);
        }

        if (!mEndedChemicalStatuses.isOnBit(Burn)) {
            if (isBurnCritical() && chemical->isOnFire()) {
                startBurn(false);
            } else {
                ChemicalAttackInfo info;
                if ((checkCanApplyChemicalStatus(&info) && info.status == Burn) ||
                    isElementActive(2)) {
                    if (chemical->getC0() != 2 && hasStatus(Ice)) {
                        endStatus(Ice);
                    } else if (info.result == ChemicalAttackInfo::Result::Ineffective) {
                        requestAttackDamage(Burn);
                    } else {
                        startBurn(!isElementActive(2) && info.status == Burn &&
                                  info.result == ChemicalAttackInfo::Result::_3);
                        if (chemical->getC0() != 2)
                            chemical->ignite(0, info.level, 0, true, 0);
                    }
                }
            }
        }
    }

    if (hasStatus(Ice)) {
        ChemicalAttackInfo info;
        if ((checkCanApplyChemicalStatus(&info) && info.status == Burn) ||
            (chemical->getC0() != 1 && !mFlags.isOn(4))) {
            endStatus(Ice);
        }
    } else {
        if (!mEndedChemicalStatuses.isOnBit(Ice)) {
            if (isImmune(Ice)) {
                mEndedChemicalStatuses.setBit(Ice);
                chemical->setFreezeDisabledMaybe(true);
            } else if (isStatusTypeDisabled(Ice)) {
                chemical->setFreezeDisabledMaybe(true);
            } else {
                chemical->setFreezeDisabledMaybe(false);
            }
        } else {
            if (canEndChemicalStatus(Ice))
                mHasIceEnded = false;
            if (!mHasIceEnded && !isImmune(Ice)) {
                mEndedChemicalStatuses.resetBit(Ice);
                if (!isStatusTypeDisabled(Ice))
                    chemical->setFreezeDisabledMaybe(false);
            }
        }

        if (!mEndedChemicalStatuses.isOnBit(Ice)) {
            ChemicalAttackInfo info;
            if ((checkCanApplyChemicalStatus(&info) && info.status == Ice) || isElementActive(1)) {
                if (info.result == ChemicalAttackInfo::Result::Ineffective) {
                    requestAttackDamage(Ice);
                } else {
                    startFrozenStatus();
                    if (hasStatus(Ice) && hasStatus(Burn))
                        endStatus(Burn);
                    if (chemical->getC0() != 1)
                        chemical->freeze();
                }
            }
        }
    }

    if (!hasStatus(Electric)) {
        const bool has_ended = mEndedChemicalStatuses.isOnBit(Electric);
        const bool is_immune = isImmune(Electric);
        if (!has_ended) {
            if (is_immune) {
                mEndedChemicalStatuses.setBit(Electric);
                chemical->setElectricityDisabledMaybe(true);
            } else if (isStatusTypeDisabled(Electric)) {
                chemical->setElectricityDisabledMaybe(true);
            } else {
                chemical->setElectricityDisabledMaybe(false);
            }
        } else if (!is_immune && canEndChemicalStatus(Electric)) {
            mEndedChemicalStatuses.resetBit(Electric);
            if (!isStatusTypeDisabled(Electric))
                chemical->setElectricityDisabledMaybe(false);
        }

        if (!chemical->isElectrifiable2())
            chemical->sub_7100D945BC(chemical->sub_7100D945AC(), 1.0f, 1.0f);

        if (!mEndedChemicalStatuses.isOnBit(Electric)) {
            ChemicalAttackInfo info;
            if ((checkCanApplyChemicalStatus(&info) && info.status == Electric) ||
                isElectrified()) {
                if (info.result == ChemicalAttackInfo::Result::Ineffective) {
                    requestAttackDamage(Electric);
                } else {
                    startElectricShockStatus();
                    if (auto* combat_actor = sead::DynamicCast<CombatActor>(actor)) {
                        combat_actor->getWeapons();
                        s32 request = 0;
                        for (s32 i = 0; i < 6; ++i) {
                            auto* weapon = sead::DynamicCast<Weapon>(
                                combat_actor->getWeapons()->getEquippedWeapon(i));
                            if (weapon && weapon->getType() == WeaponType::Shield)
                                weapon->setChemicalRequest(request);
                        }
                    }
                }
            }
        }
    }

    if (!hasStatus(Wet) && !chemical->isFlag200Set() && chemical->getC0() != 1) {
        auto* global = ksys::act::GlobalParameter::instance();
        if (global && global->getGlobalParam()) {
            const auto* param = global->getGlobalParam();
            if (chemical->getWetRatioMaybe() >= param->mWetRatioToDie.ref() ||
                chemical->getEnvWetRatioMaybe() >= param->mEnvWetRatioToDie.ref()) {
                startWet();
            } else {
                endStatus(Wet);
            }
        }
    }
}

void CommonDamageStatus::checkEnvironmentStatusStart() {
    if (!mActor->get68f() &&
        !hasAnyStatus(1 << PoisonBog | 1 << ColdWater | 1 << HotWater | 1 << Lava)) {
        return;
    }

    if (isInPoisonWater()) {
        if (isPoisonBogAffect() && !hasStatus(PoisonBog)) {
            endEnvironmentStatuses();
            startPoisonBog();
        }
    } else if (isInColdWater()) {
        if (isColdWaterAffect() && !hasStatus(ColdWater)) {
            endEnvironmentStatuses();
            startColdWater();
        }
    } else if (isInHotWater()) {
        if (isHotWaterHealAffect() && !hasStatus(HotWater)) {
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
    } else if (!isOwnerInAir() && !mFlags.isOn(4)) {
        endEnvironmentStatuses();
    }
}

void CommonDamageStatus::checkCurseStatus() {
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

bool CommonDamageStatus::checkCanApplyChemicalStatus(ChemicalAttackInfo* info) {
    auto* actor = mActor;
    bool has_tag = false;
    if (!findChemicalStatusAttackInfo(info, &has_tag)) {
        info->result = ChemicalAttackInfo::Result::Invalid;
        return false;
    }

    auto* chemical = actor->getChemicalStuff();
    switch (info->status) {
    case Burn:
        if (!isBurnCritical()) {
            if (!canStartBurn() || !chemical->isIgnitable() ||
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
        if (!canStartIce())
            info->result = ChemicalAttackInfo::Result::Ineffective;
        break;
    case Electric:
        if (!canStartElectric() || !chemical->isConductiveMaybe())
            info->result = ChemicalAttackInfo::Result::Ineffective;
        break;
    default:
        break;
    }
    return true;
}

bool CommonDamageStatus::isTouchingGrudge() {
    if (mActor->get68f() && mActor->get6fc() == ksys::phys::Material::Grudge)
        return true;

    if (auto* controller = mActor->getCharacterController()) {
        if (auto* contacts = controller->getContactPointInfo()) {
            for (const auto* point : *contacts) {
                const auto material = point->material_mask_b.getMaterial();
                if (material == ksys::phys::Material::Grudge ||
                    material == ksys::phys::Material::GrudgeSlow) {
                    return true;
                }
            }
        }
    }

    if (mDamageFieldReceiver.isReceived()) {
        return mDamageFieldReceiver.mFieldType == 0 || mDamageFieldReceiver.mFieldType == 1;
    }
    return false;
}

f32 CommonDamageStatus::getIceBreakDamageRatio() {
    if (hasStatus(Ice)) {
        if (const auto* param = getDamageParam())
            return param->mIceBreakDamageRatio.ref();
    }
    return 1.0f;
}

bool CommonDamageStatus::isIceBreakableByAtk() {
    const auto* param = getDamageParam();
    return param && param->mIceBreakableByAtk.ref();
}

bool CommonDamageStatus::isElecCancelableByAtk() {
    const auto* param = getDamageParam();
    return param && param->mElecCancelableByAtk.ref();
}

bool CommonDamageStatus::findChemicalStatusAttackInfo(ChemicalAttackInfo* info, bool* has_tag) {
    auto* actor = mActor;
    auto* damage_mgr = static_cast<DamageMgr*>(getDamageManager(actor));
    ChemicalAttackOptions options;
    options.force_effective = false;
    options.ignore_flags_maybe = true;
    options.is_shield_conductive = false;
    options.force_effective = isBurnCritical();
    ksys::act::ActorLinkConstDataAccess shield;
    getEquippedShieldAccess(&shield, mActor);
    options.is_shield_conductive = Weapon::x_2(shield);

    auto* chemical = actor->getChemicalStuff();
    if (!chemical)
        return false;

    s32 current_idx = -1;
    if (damage_mgr && damage_mgr->getAttackInfoIdx() >= 0) {
        current_idx = damage_mgr->getAttackInfoIdx();
        if (getNumSensorAttackInfo(actor) > current_idx) {
            auto* attack_info = getSensorAttackInfo(actor, damage_mgr->getAttackInfoIdx());
            if (!isSilentKillAttack(actor, attack_info) &&
                getAttackChemicalElementInfo(info, chemical, attack_info, &options)) {
                info->power = attack_info->power;
                info->attack_attr = attack_info->attr;
                info->attack_info_idx = current_idx;
                *has_tag = ksys::act::hasTag(&attack_info->_e8, 0xdf7c57f6);
                return true;
            }
        }
    }

    const s32 num = getNumSensorAttackInfo(actor);
    s32 i = 0;
    for (; i < num; ++i) {
        if (i == current_idx)
            continue;
        auto* attack_info = getSensorAttackInfo(actor, i);
        if (!attack_info->hasAttackType(0x800) || isSilentKillAttack(actor, attack_info))
            continue;
        if (getAttackChemicalElementInfo(info, chemical, attack_info, &options)) {
            info->power = attack_info->power;
            info->attack_attr = attack_info->attr;
            info->attack_info_idx = i;
            *has_tag = ksys::act::hasTag(&attack_info->_e8, 0xdf7c57f6);
            return true;
        }
    }
    return false;
}

void CommonDamageStatus::setChemicalImmune(bool immune) {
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

bool CommonDamageStatus::receiveMessage(const ksys::Message& message) {
    return mDamageFieldReceiver.receive(message) || mGerudoHeroReceiver.receive(message);
}

bool CommonDamageStatus::canEndChemicalStatus(s32 type) {
    if (auto* chemical = mActor->getChemicalStuff()) {
        switch (type) {
        case Ice:
            return !chemical->isFlag200Set();
        case Electric:
            return !(chemical->getVoltage() > 0.0f);
        }
    }
    return true;
}

void CommonDamageStatus::updateFromActor() {
    DamageStatus::updateFromActor();
}

}  // namespace uking::act
