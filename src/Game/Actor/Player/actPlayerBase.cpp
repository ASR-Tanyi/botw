#include "Game/Actor/Player/actPlayerBase.h"
#include <gsys/gsysModel.h>
#include <prim/seadMemUtil.h>
#include "Game/Actor/Damage/actDamageMgrPlayer.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actHitInfo.h"
#include "Game/Actor/actMotorcycle.h"
#include "Game/Actor/actRideInfo.h"
#include "Game/Actor/actRideable.h"
#include "Game/Actor/actSensorUtil.h"
#include "Game/Actor/actWeapon.h"
#include "Game/Event/evtEventUtil.h"
#include "Game/MagneMgr.h"
#include "Game/MotorcycleMgr.h"
#include "Game/UI/uiUtils.h"
#include "Game/gameCommonConstants.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/Attention/actAttention.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGrab.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectPlayer.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/InitTimeInfo.h"

namespace uking::act {

// 0x0000007101e7c2a0
extern const f32 cMaxTalkingSpeedForAnimalType11;
// 0x0000007101e7c268
extern const f32 cDefaultFadeInSpeed;
// 0x0000007101e7c26c
extern const f32 cDefaultFadeOutSpeed;

namespace {
ksys::util::InitConstants sInitConstants;

enum class EquipmentType {
    None,
    Sword,
    Shield,
    Bow,
    Magnetglove,
    Bomb,
    ShiekahStone,
    Unequip,
    Num,
};

const sead::SafeArray<sead::SafeString, int(EquipmentType::Num)> sEquipmentTypeNames{{
    "None",
    "Sword",
    "Shield",
    "Bow",
    "Item_Magnetglove",
    "Bomb",
    "ShiekahStone",
    "Unequip",
}};
}  // namespace

PlayerBase::PlayerBase(const CreateArg& arg)
    : CombatActor(arg), mEquipmentTypeName(sEquipmentTypeNames[int(EquipmentType::None)]),
      mPrevEquipmentTypeNameMaybe(sEquipmentTypeNames[int(EquipmentType::None)]) {
    mPendingLifeDeltas.fill(0);
    mPendingStaminaDeltas.fill(0);
    _1580.rate = 1.0f;
    _15c8.rate = 1.0f;
    _14c4.set(0, 0, -1);
    _14d0.set(0, 0, -1);
}

PlayerBase::~PlayerBase() = default;

const sead::SafeString& PlayerBase::getEquipmentTypeName(u32 type) const {
    return sEquipmentTypeNames.mBuffer[type];
}

bool PlayerBase::isSlowTime() {
    return ksys::VFR::instance()->getTimeMultiplier(0) < 1.0f;
}

bool PlayerBase::isYButtonTrig() {
    return isPlayerActionButtonTrig(mInputMaybe, 3);
}

bool PlayerBase::isAButtonHold() {
    return isPlayerActionButtonHold(mInputMaybe, 5);
}

bool PlayerBase::x_50() {
    return false;
}

bool PlayerBase::x_51() {
    return false;
}

bool PlayerBase::isRightStickButtonTrig() {
    return isPlayerActionButtonTrig(mInputMaybe, 0xf);
}

bool PlayerBase::isRideAButtonReleaseMaybe() {
    if (_c50.isOn(0x20000) || isSubjectiveView() || isDismountRequestedMaybe())
        return false;
    return isPlayerActionButtonTrig(mInputMaybe, 0x1a);
}

bool PlayerBase::isRideLButtonReleaseMaybe() {
    if (isDismountRequestedMaybe() || mInputMaybe->_11e.isOn(0xd) || isPlayingWeaponEquipAS())
        return false;
    return isPlayerActionButtonTrig(mInputMaybe, 0x1b);
}

bool PlayerBase::isMotorcycleAButtonHold() {
    if (mInputMaybe->_11e.isOn(0xd) || canTalkWhileRidingMotorcycleMaybe())
        return false;
    return isPlayerActionButtonHold(mInputMaybe, 0x26);
}

bool PlayerBase::canTalkWhileRidingMotorcycleMaybe() {
    if (!isRidingMotorcycle())
        return false;

    ksys::act::ActorLinkConstDataAccess motorcycle;
    if (!ksys::act::acquireActor(&getRideInfo()->getMountLink(), &motorcycle))
        return false;

    const auto& velocity = motorcycle.getVelocity();
    const f32 speed_sq = velocity.x * velocity.x + velocity.z * velocity.z;
    const f32 max_speed = cMaxTalkingSpeedForAnimalType11 / 30.0f;
    if (speed_sq > max_speed * max_speed)
        return false;

    switch (ksys::act::Attention::instance()->getActionCode()) {
    case ksys::act::AttActionCode::Talk:
    case ksys::act::AttActionCode::Awake: {
        ksys::act::ActorLinkConstDataAccess target;
        if (ksys::act::Attention::instance()->getLockOnTarget(&target) && target.isNPCProfile())
            return true;
        break;
    }
    case ksys::act::AttActionCode::Check:
        if (!m230())
            return true;
        break;
    default:
        break;
    }
    return false;
}

bool PlayerBase::isMotorcycleBButtonTrig() {
    if (mInputMaybe->_11e.isOn(0xd) || isUnequipping())
        return false;
    return isPlayerActionButtonTrig(mInputMaybe, 0x27);
}

bool PlayerBase::isMotorcycleBButtonHold() {
    if (mInputMaybe->_11e.isOn(0xd) || isUnequipping())
        return false;
    return isPlayerActionButtonHold(mInputMaybe, 0x27);
}

bool PlayerBase::isMotorcycleJumpButtonPressed() {
    if (mInputMaybe->_11e.isOn(0xd))
        return false;
    return isPlayerActionButtonTrig(mInputMaybe, 0x28);
}

bool PlayerBase::isRButtonTrig() {
    if (ui::isShortcutMenuStateActive() || mInputMaybe->_11e.isOn(0xd))
        return false;
    return isPlayerActionButtonTrig(mInputMaybe, 0x1c);
}

bool PlayerBase::isRButtonHold() {
    if (ui::isShortcutMenuStateActive())
        return false;
    return isPlayerActionButtonHold(mInputMaybe, 0x1c);
}

bool PlayerBase::isDpadDownHold() {
    return isPlayerActionButtonHold(mInputMaybe, 0x23);
}

// NON_MATCHING: order of the last two stores
void PlayerBase::saveAndClearFrameFlagsMaybe() {
    _d00 = _cfc;
    _cfc.makeAllZero();
    sead::MemUtil::fillZero(&_d04, sizeof(_d04));
}

bool PlayerBase::isRidingMountFastMaybe() {
    return isRidingHorse() && getRiddenHorseGear() > 1;
}

// NON_MATCHING: tail call. switchEquipment has to be defined in this file for that
void PlayerBase::switchEquipmentForEvent(const sead::SafeString& slot, s32 frames) {
    switchEquipment(slot, frames);
    const auto lock = sead::makeScopedLock(_c58);
    _c98.set(0x20);
}

void PlayerBase::markEquipSlotChangedByActorProfile(const sead::SafeString& actor_name) {
    const char* profile;
    if (!ksys::act::InfoData::instance()->getActorProfile(&profile, actor_name.cstr()))
        return;

    const sead::SafeString name = profile;
    if (name == "WeaponSmallSword" || name == "WeaponLargeSword" || name == "WeaponSpear") {
        const auto lock = sead::makeScopedLock(mWeaponChangeRequest.cs);
        mWeaponChangeRequest.requested = true;
    } else if (name == "WeaponShield") {
        const auto lock = sead::makeScopedLock(mShieldChangeRequest.cs);
        mShieldChangeRequest.requested = true;
    } else if (name == "WeaponBow") {
        const auto lock = sead::makeScopedLock(mBowChangeRequest.cs);
        mBowChangeRequest.requested = true;
    }
}

s32 getEquipSlotFromWeaponActor(ksys::act::BaseProc* weapon) {
    if (!weapon)
        return 4;

    ksys::act::ActorLinkConstDataAccess accessor(weapon);
    return getEquipSlotFromWeaponAcc(accessor);
}

s32 getEquipSlotFromWeaponAcc(const ksys::act::ActorLinkConstDataAccess& accessor) {
    switch (Weapon::getWeaponType(accessor)) {
    case WeaponType::Bow:
        return 2;
    case WeaponType::Shield:
        return 1;
    default:
        return 0;
    }
}

const sead::SafeString& PlayerBase::getEquipNodeNameMaybe(s32 weapon_idx) {
    if (weapon_idx != 1)
        return ksys::act::getWeaponBoneNameMaybe(this, weapon_idx);

    if (_cec.isOn(0x20000) || getRootAi()->isCurrentAction("盾サーフィン") || _cf0.isOn(0x800000))
        return getParam()->getRes().mGParamList->getGrab()->mSlot4Node.ref();
    return ksys::act::getWeaponBoneNameMaybe(this, 1);
}

bool PlayerBase::isCameraRuneViewfinderActiveMaybe() {
    return RuneMgr::instance()->isScopeActiveMaybe();
}

/// @return false if the actor is moving too fast for the player to talk to someone.
static bool isMountSlowEnoughToTalk(PlayerBase* player) {
    ksys::act::ActorLinkConstDataAccess mount;
    if (!ksys::act::acquireActor(&player->getRideInfo()->getMountLink(), &mount))
        return false;
    const auto& velocity = mount.getVelocity();
    const f32 speed_sq = velocity.x * velocity.x + velocity.z * velocity.z;
    const f32 max_speed = cMaxTalkingSpeedForAnimalType11 / 30.0f;
    return !(speed_sq > max_speed * max_speed);
}

static bool isLockOnTargetNpcWithAction(ksys::act::AttActionCode action) {
    ksys::act::ActorLinkConstDataAccess target;
    if (ksys::act::Attention::instance()->getTarget(ksys::act::AttType::Lock, 0, &target) &&
        target.isNPCProfile() &&
        ksys::act::Attention::instance()->getTargetActionCode(ksys::act::AttType::Lock, 0) ==
            action) {
        return true;
    }
    return false;
}

bool PlayerBase::canTalkToNpcWhileRiding() {
    if (!isRidingHorse() || getRiddenHorseGear() > 2)
        return false;
    if (getRiddenAnimalType() == 11 && !isMountSlowEnoughToTalk(this))
        return false;
    return isLockOnTargetNpcWithAction(ksys::act::AttActionCode::Talk);
}

bool PlayerBase::canAwakeNpcWhileRidingMaybe() {
    if (!isRidingHorse() || getRiddenHorseGear() > 2)
        return false;
    if (getRiddenAnimalType() == 11 && !isMountSlowEnoughToTalk(this))
        return false;
    return isLockOnTargetNpcWithAction(ksys::act::AttActionCode::Awake);
}

bool PlayerBase::isRidingMotorcycle() {
    auto* info = getRideInfo();
    if (info && info->isRidingMaybe()) {
        ksys::act::ActorLinkConstDataAccess mount;
        if (ksys::act::acquireActor(&info->getMountLink(), &mount))
            return getRiddenAnimalTypeFromAccess(mount) == 11;
    }
    return false;
}

void PlayerBase::clearSlowTimeRequester() {
    const auto lock = sead::makeScopedLock(mJustAvoidRequest.cs);
    mJustAvoidRequest.requested = false;
    mJustAvoidRequest.attacker.reset();
    mJustAvoidRequest.name = "";
}

// NON_MATCHING: the original loads all flags and has a single return
bool PlayerBase::getSlowTimeRequesterLink(ksys::act::BaseProcLink* link) {
    if (link && _c40.isOn(0x4000)) {
        *link = mJustAvoidRequest.attacker;
        return true;
    }
    return false;
}

void PlayerBase::setNewPlayerMtx(const sead::Matrix34f& mtx) {
    const auto lock = sead::makeScopedLock(mMtxRequest.cs);
    mMtxRequest.mtx = mtx;
    const auto flags_lock = sead::makeScopedLock(_ca0);
    _ce0.set(0x80);
}

void PlayerBase::addPendingLifeDelta(s32 delta) {
    mPendingLifeDeltas[sead::CoreInfo::getCurrentCoreId()] += delta;
}

void PlayerBase::addPendingLifeDeltaMaxLife() {
    const f32 delta = PlayerInfo::instance()->getMaxLifeFromPlayerActor();
    mPendingLifeDeltas[sead::CoreInfo::getCurrentCoreId()] += delta;
}

s32 PlayerBase::getStaminaTiredState(f32 stamina) {
    if (stamina < 0.0f)
        stamina = PlayerInfo::instance()->getStaminaCurrentMax();
    if (stamina > getParam()->getRes().mGParamList->getPlayer()->mEnergyTiredValue.ref())
        return 0;
    return stamina > 0.0f ? 1 : 2;
}

void PlayerBase::addPendingStaminaDeltaPerFrame(f32 delta, bool x) {
    f32 value = delta * (1.0f / 30.0f);
    if (!x && isSlowTime())
        value *= cSlowTimeRate;
    mPendingStaminaDeltas[sead::CoreInfo::getCurrentCoreId()] += value;
}

void PlayerBase::addStaminaDelta(f32 delta) {
    mPendingStaminaDeltas[sead::CoreInfo::getCurrentCoreId()] += delta;
}

void PlayerBase::addPendingStaminaDeltaMaxStamina() {
    const f32 delta = PlayerInfo::instance()->getMaxStamina();
    mPendingStaminaDeltas[sead::CoreInfo::getCurrentCoreId()] += delta;
}

void PlayerBase::fillPlayerStaminaToMax() {
    auto* info = PlayerInfo::instance();
    info->setStaminaCurrentMax(info->getMaxStamina());
}

void PlayerBase::requestAlignToRiderAttachBoneMaybe() {
    const auto lock = sead::makeScopedLock(mAlignToRiderAttachBoneRequest.cs);
    mAlignToRiderAttachBoneRequest.requested = true;
}

bool PlayerBase::canStartEvent() {
    if (isRidingHorse()) {
        if (auto* mount = getRideInfo()->getMountActor()) {
            auto* rider_link = mount->getRiderLink();
            if (rider_link && (rider_link->getFlags() & 0x28))
                return false;
        }
    }

    auto* motorcycle_mgr = MotorcycleMgr::instance();
    if (motorcycle_mgr && motorcycle_mgr->is17bSet() && motorcycle_mgr->hasMotorcycle())
        return false;

    if (_14c0)
        return false;
    if (!(_14c4.x <= sead::Mathf::epsilon()))
        return false;
    return _14d0.x <= sead::Mathf::epsilon();
}

s32 PlayerBase::getAttackCutType() {
    if (_cf4.isOn(0x8000)) {
        if (mWeaponType == 0)
            return 1;
        if (isHoldingKatana())
            return 2;
    }
    return 0;
}

void PlayerBase::clearStatusEffectValues(bool keep_extra) {
    const auto lock = sead::makeScopedLock(mStatusEffectRequest.cs);
    auto& request = mStatusEffectRequest;
    request.climb_vel = {};
    request.swim_vel = {};
    request.vel = {};
    if (!keep_extra) {
        request.extra_energy = {};
        request.extra_life = {};
    }
    request.items = {};
}

void PlayerBase::setItemVel(s32 level, f32 time) {
    const auto lock = sead::makeScopedLock(mStatusEffectRequest.cs);
    mStatusEffectRequest.vel.value = level;
    mStatusEffectRequest.vel.time = time;
}

void PlayerBase::setItemSwimVel(s32 level, f32 time) {
    const auto lock = sead::makeScopedLock(mStatusEffectRequest.cs);
    mStatusEffectRequest.swim_vel.value = level;
    mStatusEffectRequest.swim_vel.time = time;
}

void PlayerBase::setItemClimbVel(s32 level, f32 time) {
    const auto lock = sead::makeScopedLock(mStatusEffectRequest.cs);
    mStatusEffectRequest.climb_vel.value = level;
    mStatusEffectRequest.climb_vel.time = time;
}

void PlayerBase::setExtraLife(s32 extra_life, f32 time) {
    const auto lock = sead::makeScopedLock(mStatusEffectRequest.cs);
    mStatusEffectRequest.extra_life.value = extra_life;
    mStatusEffectRequest.extra_life.time = time;
}

void PlayerBase::setExtraEnergy(f32 extra_energy, f32 time) {
    const auto lock = sead::makeScopedLock(mStatusEffectRequest.cs);
    mStatusEffectRequest.extra_energy.value = extra_energy;
    mStatusEffectRequest.extra_energy.time = time;
}

void PlayerBase::setItemAttack(s32 level, f32 time) {
    const auto lock = sead::makeScopedLock(mStatusEffectRequest.cs);
    mStatusEffectRequest.items.attack.value = level;
    mStatusEffectRequest.items.attack.time = time;
}

void PlayerBase::setItemDefence(s32 level, f32 time) {
    const auto lock = sead::makeScopedLock(mStatusEffectRequest.cs);
    mStatusEffectRequest.items.defence.value = level;
    mStatusEffectRequest.items.defence.time = time;
}

void PlayerBase::setItemHotLevelAdd(s32 level, f32 time) {
    const auto lock = sead::makeScopedLock(mStatusEffectRequest.cs);
    mStatusEffectRequest.items.hot_level.value = level;
    mStatusEffectRequest.items.hot_level.time = time;
}

void PlayerBase::setItemColdResistLevelAdd(s32 level, f32 time) {
    const auto lock = sead::makeScopedLock(mStatusEffectRequest.cs);
    mStatusEffectRequest.items.cold_resist_level.value = level;
    mStatusEffectRequest.items.cold_resist_level.time = time;
}

void PlayerBase::setItemBurnLevelAdd(s32 level, f32 time) {
    const auto lock = sead::makeScopedLock(mStatusEffectRequest.cs);
    mStatusEffectRequest.items.burn_level.value = level;
    mStatusEffectRequest.items.burn_level.time = time;
}

void PlayerBase::setItemFreezeLevelAdd(s32 level, f32 time) {
    const auto lock = sead::makeScopedLock(mStatusEffectRequest.cs);
    mStatusEffectRequest.items.freeze_level.value = level;
    mStatusEffectRequest.items.freeze_level.time = time;
}

void PlayerBase::setItemElectricLevelAdd(s32 level, f32 time) {
    const auto lock = sead::makeScopedLock(mStatusEffectRequest.cs);
    mStatusEffectRequest.items.electric_level.value = level;
    mStatusEffectRequest.items.electric_level.time = time;
}

void PlayerBase::setItemLightningLevelAdd(s32 level, f32 time) {
    const auto lock = sead::makeScopedLock(mStatusEffectRequest.cs);
    mStatusEffectRequest.items.lightning_level.value = level;
    mStatusEffectRequest.items.lightning_level.time = time;
}

void PlayerBase::setItemNoise(s32 level, f32 time) {
    const auto lock = sead::makeScopedLock(mStatusEffectRequest.cs);
    mStatusEffectRequest.items.noise.value = level;
    mStatusEffectRequest.items.noise.time = time;
}

void PlayerBase::setWarpEffectValue(f32 value) {
    const auto lock = sead::makeScopedLock(mWarpEffect.cs);
    mWarpEffect.requested = true;
    mWarpEffect.value = value;
}

bool PlayerBase::isGroundForEvent() {
    if (_cf0.isOn(0x20000))
        return false;

    auto* damage_mgr = sead::DynamicCast<DamageMgr>(getDamageMgr());
    if (damage_mgr && damage_mgr->checkFlag216(4))
        return false;

    if (_cf4.isOn(2) || _c98.isOn(0x20000))
        return false;

    if (getRagdollMaybe()->_110.isOn(0x40) || getRagdollMaybe()->_110.isOn(0x200))
        return false;

    if (_cec.isOn(0x80000000))
        return false;

    auto* controller = getCharacterController();
    if (controller && controller->isSlidingMaybe())
        return false;

    if (isRidingHorse()) {
        if (auto* mount = getRideInfo()->getMountActor())
            return isActorOnGroundContact(mount, true);
    }

    if (_cfc.isOn(1))
        return true;
    return isSwimming();
}

bool PlayerBase::x_2() {
    return getRagdollMaybe()->_110.isOn(0x40) || getRagdollMaybe()->_110.isOn(0x200);
}

bool PlayerBase::hasSensorAttackInfo() {
    return act::hasSensorAttackInfo(this);
}

bool PlayerBase::hasAttackInfo() {
    return act::hasAttackInfo(this);
}

bool PlayerBase::isStunnedMaybe() {
    auto* damage_mgr = sead::DynamicCast<DamageMgrPlayer>(getDamageMgr());
    if (damage_mgr && damage_mgr->get22c() > 0.0f)
        return true;
    return false;
}

bool PlayerBase::isSensorAttackInfoFlag2SetMaybe() {
    return hasSensorAttackInfo() && act::getSensorAttackInfo(this, 0)->isFlag2Set();
}

SensorAttackInfo* PlayerBase::getFirstSensorAttackInfo() {
    return getSensorAttackInfo(this, 0);
}

AttackInfo* PlayerBase::getFirstAttackInfo() {
    return getAttackInfo(this, 0);
}

bool PlayerBase::isEquipChangeBlocked() {
    if (event::hasActiveEvent())
        return false;
    if (isSwimming() || (isClimbing() && !_cec.isOn(0x200)) || _cf0.isOn(0x20000) ||
        _cec.isOn(0x80002) || hasElementState(4)) {
        return true;
    }
    return hasElementState(3);
}

bool PlayerBase::isEventActiveMaybe() {
    return event::hasActiveEvent();
}

bool PlayerBase::isInHoldBlockingState() {
    if (event::hasActiveEvent())
        return false;
    if (isSwimming() || isClimbing() || _cf4.isOn(2) || isOnLadder() || _cf0.isOn(0x20000) ||
        _cec.isOn(0x80000) || isRidingHorse() || isShieldRide() || isInAir() ||
        _cec.isOn(0x80000008) || _c44.isOn(0x200000) || hasElementState(4) || hasElementState(3) ||
        _cf4.isOn(0x10000000) ||
        (getRootAi() && getRootAi()->isCurrentAction("ドアを押して開ける"))) {
        return true;
    }
    return false;
}

bool PlayerBase::x_52() {
    return false;
}

bool PlayerBase::checkCanUseRuneCommon() {
    if (isInAir() && !_cf0.isOn(8))
        return false;
    if (_cec.isOn(0x80000000) || _cf0.isOn(0x2000000))
        return false;
    if (isDoingChargeAttack() &&
        !getASList()->checkEvent(0x2d, nullptr, 0, 0, &ksys::as::ASPlayer::checkHoldEvent, true))
        return false;
    if (_cf0.isOn(0x20000) || isRidingHorse() || isSwimming() || isClimbing() || isOnLadder() ||
        _cec.isOn(0x80000) || _cf4.isOn(2) || isParagliderOut() || _cf0.isOn(0x800000) ||
        event::hasActiveEvent() || isUnequipping() || isItemOrBombStartASPlaying() ||
        _cf0.isOn(0x40000000) || _cf4.isOn(4) || _c44.isOn(0x200000) ||
        (isSquatting() && _c50.isOn(0x200))) {
        return false;
    }
    return mPrevEquipmentTypeNameMaybe == sEquipmentTypeNames[int(EquipmentType::None)] ||
           mPrevEquipmentTypeNameMaybe == sEquipmentTypeNames[int(EquipmentType::ShiekahStone)];
}

bool PlayerBase::checkCanUseMagnesis() {
    if (MagneMgr::instance()->isMagneGrabbing() || isShieldRide())
        return false;
    return checkCanUseRuneCommon();
}

bool PlayerBase::checkCanUseRemoteBomb() {
    auto* rune_mgr = RuneMgr::instance();
    if (rune_mgr->isSelectedRune(RuneType::RoundBomb)) {
        if (!rune_mgr->isRemoteBombAlive(RuneType::RoundBomb) &&
            mPrevEquipmentTypeNameMaybe != sEquipmentTypeNames[int(EquipmentType::None)] &&
            mPrevEquipmentTypeNameMaybe != sEquipmentTypeNames[int(EquipmentType::Unequip)]) {
            return false;
        }
    } else if (rune_mgr->isSelectedRune(RuneType::SquareBomb)) {
        if (!rune_mgr->isRemoteBombAlive(RuneType::SquareBomb) &&
            mPrevEquipmentTypeNameMaybe != sEquipmentTypeNames[int(EquipmentType::None)] &&
            mPrevEquipmentTypeNameMaybe != sEquipmentTypeNames[int(EquipmentType::Unequip)]) {
            return false;
        }
    }

    if (_cec.isOn(0x80001008) || _cf0.isOn(0x2000000))
        return false;
    if (isDoingChargeAttack() &&
        !getASList()->checkEvent(0x2d, nullptr, 0, 0, &ksys::as::ASPlayer::checkHoldEvent, true))
        return false;
    if (_cf0.isOn(0x20000) || isRidingHorse() || isSwimming() || isClimbing() || isOnLadder() ||
        _cec.isOn(0x80000) || _cf4.isOn(2) || _cf0.isOn(0x800000) || event::hasActiveEvent() ||
        isItemStartASPlaying()) {
        return false;
    }
    if (_cf0.isOn(0x40000000) &&
        !getASList()->checkEvent(2, nullptr, 0, 0, &ksys::as::ASPlayer::checkHoldEvent, true))
        return false;
    return !_cf4.isOn(4);
}

bool PlayerBase::checkCanUseCamera() {
    if (isInAir() || _cec.isOn(0x80000000) || _cf0.isOn(0x2020000) || isRidingHorse() ||
        isShieldRide() || isSwimming() || isClimbing() || isOnLadder() || _cec.isOn(0x80000) ||
        isParagliderOut() || _cf0.isOn(0x800000) || event::hasActiveEvent() ||
        isPlayingItemEquipOrBombReadyAS() || _cf4.isOn(4) || _c44.isOn(0x200000) ||
        _cec.isOn(0x20)) {
        return false;
    }
    if (isSquatting())
        return !_c50.isOn(0x200);
    return true;
}

bool PlayerBase::checkCanUseMotorcycle() {
    if (isShieldRide())
        return false;
    return checkCanUseRuneCommon();
}

bool PlayerBase::checkCanUseAmiibo() {
    if (isShieldRide())
        return false;
    return checkCanUseRuneCommon();
}

bool PlayerBase::getRiddenMotorcycleVec1178AndFlag(sead::Vector3f* vec) {
    ksys::act::ActorLinkConstDataAccess motorcycle;
    if (!ksys::act::acquireActor(&PlayerInfo::instance()->getHorseLink(), &motorcycle))
        return false;
    if (!isMotorcycleFromAccess(motorcycle))
        return false;
    return getMotorcycleVec1178AndFlagFromAccessMaybe(motorcycle, vec);
}

bool PlayerBase::isRidingHorse() {
    auto* info = getRideInfo();
    return info && info->isRidingMaybe();
}

bool PlayerBase::isRidingRideableWithFlag400() {
    auto* mount = getRideInfo()->getMountActor();
    if (!mount)
        return false;
    auto* rideable = mount->getRideable();
    if (rideable && rideable->isFlag400OnMaybe())
        return true;
    return false;
}

bool PlayerBase::runeMgrCheckCanUseRoundBomb() {
    return RuneMgr::instance()->checkIsSelectedRuneAndCanUse(RuneType::RoundBomb, this);
}

bool PlayerBase::runeMgrCheckCanUseSquareBomb() {
    return RuneMgr::instance()->checkIsSelectedRuneAndCanUse(RuneType::SquareBomb, this);
}

bool PlayerBase::runeMgrCheckCanUseMagnesis() {
    return RuneMgr::instance()->checkIsSelectedRuneAndCanUse(RuneType::Magnesis, this);
}

bool PlayerBase::runeMgrCheckCanUseCryonis() {
    return RuneMgr::instance()->checkIsSelectedRuneAndCanUse(RuneType::Cryonis, this);
}

bool PlayerBase::runeMgrCheckCanUseCamera() {
    return RuneMgr::instance()->checkIsSelectedRuneAndCanUse(RuneType::Camera, this);
}

bool PlayerBase::runeMgrCheckIsCameraSelected() {
    auto* rune_mgr = RuneMgr::instance();
    if (!rune_mgr->isAimingMaybe())
        return false;
    return rune_mgr->isSelectedRune(RuneType::Camera);
}

bool PlayerBase::isInWaterMaybe() {
    auto* controller = getCharacterController();
    if (!controller)
        return false;
    return controller->isInWaterMaybe();
}

bool PlayerBase::x_53() {
    if (!_cf0.isOn(0x800000))
        return false;
    auto* ragdoll = getRagdollMaybe();
    if (!ragdoll->_b8)
        return false;
    return ragdoll->_b8->_74.isOn(1);
}

bool PlayerBase::isRuneAiming() {
    return RuneMgr::instance()->isAimingMaybe();
}

bool PlayerBase::isRuneUseTriggered() {
    return RuneMgr::instance()->isUseTriggeredMaybe();
}

bool PlayerBase::isAmiiboRuneActiveMaybe() {
    return RuneMgr::instance()->isAmiiboActiveMaybe();
}

const sead::Vector3f& PlayerBase::getPlayerPosForPostCalc() {
    return PlayerInfo::instance()->getPlayerPosForPostCalc();
}

void PlayerBase::setAwarenessSourceDisabled(bool disabled) {
    if (getAwarenessSourceHolder())
        getAwarenessSourceHolder()->setDisabled(disabled);
}

f32 PlayerBase::getChemicalIceRatio() {
    auto* chemical = getChemicalStuff();
    return chemical ? chemical->getIceRatioMaybe() : 0.0f;
}

s32 PlayerBase::getFireResistantLevel() {
    auto* chemical = getChemicalStuff();
    if (!chemical)
        return 0;
    return chemical->getFireResistantLevel();
}

bool PlayerBase::isFireResistantLevel3() {
    auto* chemical = getChemicalStuff();
    if (!chemical)
        return false;
    return chemical->getFireResistantLevel() == 3;
}

bool PlayerBase::hasActiveChemicalStatusEffect() {
    auto* chemical = getChemicalStuff();
    if (chemical && (chemical->sub_7100D914C0() > 0 || chemical->isFlag10Set()))
        return true;
    return false;
}

bool PlayerBase::isChemicalElementEffectActive() {
    auto* chemical = getChemicalStuff();
    if (!chemical)
        return false;
    return chemical->sub_7100D91508();
}

f32 PlayerBase::getRemoteBombReloadTime() {
    const bool lv2 = ksys::gdt::getFlag_IsGet_Obj_RemoteBombLv2();
    const auto* param = getParam()->getRes().mGParamList->getPlayer();
    const f32& time_lv2 = param->mBombReloadTime2.ref();
    const f32& time_lv1 = param->mBombReloadTime1.ref();
    return lv2 ? time_lv2 : time_lv1;
}

void PlayerBase::onMaxPositionExceeded(ksys::phys::RigidBody* body) {
    sead::Vector3f pos;
    body->getPosition(&pos);
}

bool PlayerInfo::acquirePlayer(ksys::act::ActorLinkConstDataAccess* accessor) {
    auto* info = instance();
    if (!info)
        return false;
    ksys::act::acquireActor(&info->getPlayerLink(), accessor);
    return accessor->hasProc();
}

bool hasPlayerProc() {
    auto* info = PlayerInfo::instance();
    if (!info)
        return false;
    return info->getPlayerLink().hasProc();
}

void PlayerBase::requestAlphaMaybe(const ksys::act::ActorLinkConstDataAccess& accessor, f32 alpha,
                                   f32 speed) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return;

    auto& request = player->mAlphaRequest;
    const auto lock = sead::makeScopedLock(request.cs);
    request.alpha = alpha;
    if (speed == -1.0f) {
        if (player->m139() < alpha)
            speed = cDefaultFadeInSpeed;
        else
            speed = cDefaultFadeOutSpeed;
    }
    request.speed = speed;
    request.requested = true;
}

PlayerBase* PlayerBase::getPlayerBaseMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    return sead::DynamicCast<PlayerBase>(accessor.getActor());
}

void PlayerBase::setLinkedEnemyMaybe(const ksys::act::ActorLinkConstDataAccess& accessor,
                                     ksys::act::BaseProc* enemy) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return;

    const auto lock = sead::makeScopedLock(player->mLinkedEnemy.cs);
    player->mLinkedEnemy.link.acquire(enemy, false);
}

void PlayerBase::requestJustAvoidMaybe(const ksys::act::ActorLinkConstDataAccess& accessor, bool x,
                                       const sead::SafeString& name,
                                       ksys::act::BaseProc* attacker) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return;

    auto& request = player->mJustAvoidRequest;
    const auto lock = sead::makeScopedLock(request.cs);
    request.requested = x;
    request.attacker.acquire(attacker, false);
    request.name = name;
}

void PlayerBase::setExtraEnergy(const ksys::act::ActorLinkConstDataAccess& accessor,
                                f32 extra_energy) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return;

    const auto lock = sead::makeScopedLock(player->mStatusEffectRequest.cs);
    player->mStatusEffectRequest.extra_energy.value = extra_energy;
    player->mStatusEffectRequest.extra_energy.time = 0.0f;
}

void PlayerBase::setExtraLife(const ksys::act::ActorLinkConstDataAccess& accessor, f32 extra_life) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return;

    const s32 life = extra_life;
    const auto lock = sead::makeScopedLock(player->mStatusEffectRequest.cs);
    player->mStatusEffectRequest.extra_life.value = life;
    player->mStatusEffectRequest.extra_life.time = 0.0f;
}

void PlayerBase::setMtx(const ksys::act::ActorLinkConstDataAccess& accessor,
                        const sead::Matrix34f& mtx) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return;

    const auto lock = sead::makeScopedLock(player->mMtxRequest.cs);
    player->mMtxRequest.mtx = mtx;
    const auto flags_lock = sead::makeScopedLock(player->_ca0);
    player->_ce0.set(0x80);
}

bool PlayerBase::clearStatusEffectsMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    player->applyPendingStatusEffects();
    return true;
}

bool PlayerBase::refillStaminaIfEventActiveMaybe(
    const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    if (!event::hasActiveEvent())
        return false;
    auto* info = PlayerInfo::instance();
    info->setStaminaCurrentMax(info->getMaxStamina());
    return true;
}

bool PlayerBase::refillLifeIfEventActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    if (!event::hasActiveEvent())
        return false;
    auto* info = PlayerInfo::instance();
    info->setLifeForPlayerActor(info->getMaxLifeFromPlayerActor());
    return true;
}

bool PlayerBase::getAttachedTargetActor(const ksys::act::ActorLinkConstDataAccess& accessor,
                                        ksys::act::ActorLinkConstDataAccess* target) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    accessor.debugLog(0, "getAttachedTargetActor");
    if (!target)
        return false;
    auto* ragdoll = player->getRagdollMaybe();
    if (!ragdoll || !ragdoll->_b0)
        return false;
    auto& link = ragdoll->_b0->link;
    ksys::act::acquireActor(&link, target);
    return link.hasProc();
}

bool PlayerBase::getLastDamageAttacker(const ksys::act::ActorLinkConstDataAccess& accessor,
                                       sead::SafeString* name) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    accessor.debugLog(0, "getLastDamageAttacker");
    *name = player->mLastDamageAttackerName;
    return true;
}

bool PlayerBase::setRestartBuf(const ksys::act::ActorLinkConstDataAccess& accessor,
                               const sead::Vector3f& pos, f32 angle) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    accessor.debugLog(1, "setRestartBuf");
    auto& request = player->mRestartRequest;
    const auto lock = sead::makeScopedLock(request.cs);
    request.pos = pos;
    request.angle = angle;
    request.requested = true;
    return true;
}

bool PlayerBase::isRidingThisSandSeal(const ksys::act::ActorLinkConstDataAccess& accessor,
                                      ksys::act::Actor* sand_seal) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->mSandSealLink.hasProcById(sand_seal);
}

bool PlayerBase::getSandSealActor(const ksys::act::ActorLinkConstDataAccess& accessor,
                                  ksys::act::ActorLinkConstDataAccess* sand_seal) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player || !player->mSandSealLink.hasProcInCalcState())
        return false;
    return ksys::act::acquireActor(&player->mSandSealLink, sand_seal);
}

bool PlayerBase::isArmorSeriesInSlotMaybe(const ksys::act::ActorLinkConstDataAccess& accessor,
                                          u32 slot, const sead::SafeString& series) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->isArmorSeriesInSlot(slot, series);
}

bool PlayerBase::isMainWeaponHitEnemy(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    accessor.debugLog(2, "isMainWeaponHitEnemy");
    ksys::act::ActorLinkConstDataAccess weapon;
    auto& link = player->getWeapons()->getSlot(0).link;
    if (link.hasProc())
        ksys::act::acquireActor(&link, &weapon);
    return Weapon::isHitEnemy(weapon);
}

bool PlayerBase::isTouchingRemainsFireMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player || player->_cfc.isOn(1))
        return false;

    auto* chemical = player->getChemicalStuff();
    if (!chemical || chemical->getHeatLevelMaybe() < 4)
        return false;

    auto* source = chemical->getHeatSource();
    if (!source)
        return false;

    const f32 source_height = source->getPosition().y;
    if (chemical->getPositionMaybe().y < source_height)
        return false;

    auto* source_chemical = source->getOwner();
    return source_chemical && source_chemical->getShape()->getName() == "RemainsFire";
}

bool PlayerBase::reserveParashawlStart(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    const auto lock = sead::makeScopedLock(player->mParashawlStartRequest.cs);
    player->mParashawlStartRequest.requested = true;
    return true;
}

const sead::Vector3f&
PlayerBase::getPosCopyMagnesis(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return sead::Vector3f::zero;
    return player->getPosCopyMagnesis();
}

const sead::Vector3f&
PlayerBase::getPosCopyMagnesis2(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return sead::Vector3f::zero;
    return player->getAimDir();
}

void PlayerBase::getMaskType(const ksys::act::ActorLinkConstDataAccess& accessor,
                             sead::BufferedSafeString* type) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (player)
        player->getMaskType(type);
    else
        *type = sead::SafeString::cEmptyString;
}

void PlayerBase::getArmorSeriesType(const ksys::act::ActorLinkConstDataAccess& accessor,
                                    sead::BufferedSafeString* type) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (player)
        player->getArmorSeriesType(type);
    else
        *type = sead::SafeString::cEmptyString;
}

void PlayerBase::getEnemyTeam(const ksys::act::ActorLinkConstDataAccess& accessor,
                              sead::BufferedSafeString* team) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (player)
        player->getEnemyTeam(team);
    else
        *team = sead::SafeString::cEmptyString;
}

bool PlayerBase::isFullArmorSeriesSetMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->isFullArmorSeriesSet();
}

bool PlayerBase::isEquipedDyedArmor(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->isEquippedDyedArmor();
}

s32 PlayerBase::getNumEquippedDyeableArmorsMaybe(
    const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return 0;
    return player->getNumEquippedDyeableArmors();
}

bool PlayerBase::isAnyArmorSlotEmpty(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->isAnyArmorSlotEmpty();
}

bool PlayerBase::isBowAimCameraActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player || player->m359())
        return false;
    return player->isBowEquipmentType() && !player->_c40.isOn(0x40000000);
}

bool PlayerBase::isFireHeroActive(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->isFireHeroActive();
}

bool PlayerBase::isRideJumpingMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->_cf0.isOn(0x80000000);
}

bool PlayerBase::isGettingOffHorseMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->_cec.isOn(0x200000);
}

bool PlayerBase::isGuidedMoveActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->_cec.isOn(0x400000);
}

bool PlayerBase::isHorseGetOffPastThresholdMaybe(
    const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->_cec.isOn(0x800000);
}

bool PlayerBase::isShieldOrBoardSurfingMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->_cf0.isOn(0x800000);
}

bool PlayerBase::isClimbingStep(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player || !player->getRootAi())
        return false;
    return player->getRootAi()->isCurrentAction("段差登り");
}

bool PlayerBase::isCameraChaseBlocked(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->isCameraChaseBlocked();
}

bool PlayerBase::isDiveMoveActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->isDiveMoveActive();
}

bool PlayerBase::isSubjectViewActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->_cf0.isOn(0x80000);
}

bool PlayerBase::isRuneScopeActive(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return RuneMgr::instance()->isScopeActiveMaybe();
}

bool PlayerBase::hasFallenOutOfWorld(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->_c48.isOn(0x80000);
}

f32 PlayerBase::getStopTimerReloadTime(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return 0.0f;
    return player->getParam()->getRes().mGParamList->getPlayer()->mStopTimerReloadTime.ref();
}

f32 PlayerBase::getStopTimerBlowAngle(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return 0.0f;
    return player->getParam()->getRes().mGParamList->getPlayer()->mStopTimerBlowAngle.ref();
}

f32 PlayerBase::getStopTimerBlowSpeedLimit(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return 0.0f;
    return player->getParam()->getRes().mGParamList->getPlayer()->mStopTimerBlowSpeedLimit.ref();
}

s32 PlayerBase::getStopTimerImpulseMaxCountSmallSword(
    const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return 1;
    return player->getParam()
        ->getRes()
        .mGParamList->getPlayer()
        ->mStopTimerImpluseMaxCountSmallSword.ref();
}

s32 PlayerBase::getStopTimerImpulseMaxCountLargeSword(
    const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return 1;
    return player->getParam()
        ->getRes()
        .mGParamList->getPlayer()
        ->mStopTimerImpluseMaxCountLargeSword.ref();
}

s32 PlayerBase::getStopTimerImpulseMaxCountSpear(
    const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return 1;
    return player->getParam()
        ->getRes()
        .mGParamList->getPlayer()
        ->mStopTimerImpluseMaxCountSpear.ref();
}

f32 PlayerBase::getAncientAttackRate(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return 1.0f;
    return player->getAncientAttackRate();
}

bool PlayerBase::checkAttachedTargetActorFlagsMaybe(
    const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->getRagdollMaybe()->_110.isOn(0x40) ||
           player->getRagdollMaybe()->_110.isOn(0x200);
}

bool PlayerBase::setPlayerStateToUnequipAndWait(
    const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    accessor.debugLog(0, "method");
    player->setPlayerStateToUnequipAndWait();
    return true;
}

bool PlayerBase::isNoStandSquat(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    accessor.debugLog(0, "isNoStandSquat");
    return player->_c50.isOn(0x200);
}

bool PlayerBase::forbidComebackMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    accessor.debugLog(1, "method");
    const auto lock = sead::makeScopedLock(player->_ca0);
    player->_ce0.set(8);
    return true;
}

bool PlayerBase::setGuardianTargetingPlayerMaybe(
    const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    accessor.debugLog(1, "method");
    const auto lock = sead::makeScopedLock(player->_ca0);
    player->_ce0.set(0x20);
    return true;
}

bool PlayerBase::isBgCrossFoot(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    accessor.debugLog(1, "isBgCrossFoot");
    return player->_cfc.isOn(1);
}

bool PlayerBase::isBgCrossSlideFoot(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    accessor.debugLog(1, "isBgCrossSlideFoot");
    return player->_cfc.isOn(4);
}

bool PlayerBase::isGroundForEvent(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    accessor.debugLog(1, "isGroundForEvent");
    return player->isGroundForEvent();
}

bool PlayerBase::isHitRoof(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    accessor.debugLog(1, "isHitRoof");
    return player->_cfc.isOn(0x80);
}

bool PlayerBase::isShieldRideOnGround(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    accessor.debugLog(1, "isShieldRideOnGround");
    return player->_cf0.isOn(0x800000) && !player->_cec.isOn(0x20000) && player->_cfc.isOn(1);
}

bool PlayerBase::isNoShieldDamageFloor(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    accessor.debugLog(1, "isNoShieldDamageFloor");
    return player->isNoShieldDamageFloor();
}

bool PlayerBase::isOnRaft(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    accessor.debugLog(1, "isOnRaft");
    return player->_c98.isOn(0x200);
}

bool PlayerBase::isOnIceMakerBlock(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    accessor.debugLog(1, "isOnIceMakerBlock");
    return player->_c98.isOn(0x400);
}

const ksys::act::BaseProcLink&
PlayerBase::getSpAttackTarget(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return ksys::act::getDummyBaseProcLink();
    accessor.debugLog(1, "getSpAttackTarget");
    return player->getSpAttackTarget();
}

bool PlayerBase::isInWater(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    accessor.debugLog(1, "isInWater");
    auto* controller = player->getCharacterController();
    if (!controller)
        return false;
    return controller->isInWaterMaybe();
}

const sead::Vector3f&
PlayerBase::getLookAtPosForCamera(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return sead::Vector3f::zero;
    accessor.debugLog(1, "getLookAtPosForCamera");
    return player->mCameraLookAtPos;
}

bool PlayerBase::isSlowStartInterval(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    accessor.debugLog(1, "isSlowStartInterval");
    return player->_c4c.isOn(0x8000);
}

bool PlayerBase::isDead(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return true;
    return player->_cf0.isOn(0x100);
}

bool PlayerBase::isSpinAttackActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->_cf4.isOn(0x8000);
}

bool PlayerBase::isLargeSwordSpinAttack(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->_c4c.isOn(0x20);
}

bool PlayerBase::isCutTurnActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->_cf4.isOn(0x10000);
}

f32 PlayerBase::getArrowChargeRate(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return 1.0f;
    return player->getArrowChargeRate();
}

f32 PlayerBase::getBowSlowRateDiam(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return 1.0f;
    if (ksys::VFR::instance()->getTimeMultiplier(0) < 1.0f && player->_cf4.isOn(0x20000))
        return player->getParam()->getRes().mGParamList->getPlayer()->mBowSlowRateDiam.ref();
    return 1.0f;
}

bool PlayerBase::isBowEquipmentTypeMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->isBowEquipmentType();
}

bool PlayerBase::isReloadingOrChargingOrShootingBow(
    const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->isReloadingOrChargingOrShootingBow();
}

bool PlayerBase::isPlayingWeaponThrowChargeOrThrowAS(
    const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->isPlayingWeaponThrowChargeOrThrowAS();
}

bool PlayerBase::isAiming(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->_c44.isOn(0x100) && !player->_d11;
}

bool PlayerBase::isThrowingMasterSwordMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->isPlayingWeaponThrowAS() && player->isMasterSwordEquipped();
}

bool PlayerBase::isParagliderOut(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->isParagliderOut();
}

bool PlayerBase::canStartJustAvoidSlowMotion(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    if (ksys::VFR::instance()->getTimeMultiplier(0) < 1.0f)
        return false;
    return !player->_c4c.isOn(0x8000);
}

s32 PlayerBase::getExtraEnergy(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return 0;
    return player->getExtraEnergy();
}

s32 PlayerBase::getExtraLife(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return 0;
    return player->getExtraLife();
}

f32 PlayerBase::getHitSlowRate(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return 1.0f;
    return player->getParam()->getRes().mGParamList->getPlayer()->mHitSlowRate.ref();
}

bool PlayerBase::isAttackActionActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->_cf0.isOn(0x2000000);
}

bool PlayerBase::isCutReverseActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->_cec.isOn(0x1000000);
}

bool PlayerBase::isWearingNoArmor(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->_c44.isOn(0x20);
}

bool PlayerBase::isWearingNoUpperArmor(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->_c44.isOn(0x40);
}

bool PlayerBase::isRidingSandSeal(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->_cec.isOn(0x20000);
}

bool PlayerBase::isShieldSurfing(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->_cec.isOn(0x40000);
}

s32 PlayerBase::x_9(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return 0;
    return player->_d18;
}

bool PlayerBase::isPlayerControlActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->_cec.isOn(0x2000000);
}

f32 PlayerBase::getEquippedBowLength(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return 0.0f;
    return player->getEquippedBowLength();
}

bool PlayerBase::isInAirMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->isInAir();
}

bool PlayerBase::isPlayingItemEquipOrBombReadyAS(
    const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->isPlayingItemEquipOrBombReadyAS();
}

bool PlayerBase::isCarryingObject(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->_d11;
}

bool PlayerBase::isDamageOrDeathActionActiveMaybe(
    const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return true;
    return player->_cec.isOn(0x80000000);
}

bool PlayerBase::isLargeDamageActive(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->_cf0.isOn(1);
}

bool PlayerBase::isBlownOffOrDying(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->isBlownOffOrDying();
}

bool PlayerBase::isSuperJumping(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return true;
    return player->_cf0.isOn(0x1000);
}

bool PlayerBase::isClimbingMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->isClimbing();
}

bool PlayerBase::isSlopeSliding(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->_cf0.isOn(0x20000);
}

bool PlayerBase::isSwimming(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->isSwimming();
}

bool PlayerBase::isIndoorsMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->_c48.isOn(8);
}

bool PlayerBase::isSquatting(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->isSquatting();
}

bool PlayerBase::isSquattingStillMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->_cec.isOnAll(5);
}

bool PlayerBase::isDashing(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->isDashing();
}

bool PlayerBase::isDoorPushOpenActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->_cf4.isOn(4);
}

bool PlayerBase::isWaterFallActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->isWaterFallActive();
}

bool PlayerBase::isAscendingWaterFallAfterZoraJump(
    const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->_cf0.isOn(0x4000) && player->_c48.isOn(0x1000000);
}

bool PlayerBase::isXButtonTrigMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return isPlayerActionButtonTrig(player->mInputMaybe, 0x25);
}

bool PlayerBase::isWaterDivingJumpActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->_cec.isOn(0x2000);
}

bool PlayerBase::isDyingOrRespawning(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->isDyingOrRespawning();
}

bool PlayerBase::isShieldRide(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->isShieldRide();
}

bool PlayerBase::isCarryingHideBarrel(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->_c44.isOn(0x200000);
}

bool PlayerBase::isDoingChargeAttack(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->isDoingChargeAttack();
}

bool PlayerBase::isZoomRapidBowEquipped(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->_c44.isOn(0x20000);
}

bool PlayerBase::isInBowShootState(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->isInBowShootState();
}

bool PlayerBase::isPullSwordFailingMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->_c48.isOn(0x4000000);
}

bool PlayerBase::isSlowTimeActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->_c40.isOn(0x4000);
}

s32 PlayerBase::getAttackComboCount(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return 0;
    return player->getAttackComboCount();
}

s32 PlayerBase::m298_271(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return 0;
    return player->m298(player->getWeaponType());
}

bool PlayerBase::isForceBlowDamageActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->_cf4.isOn(0x40000000);
}

bool PlayerBase::isMasterSwordAtFullLife(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->isMasterSwordAtFullLife();
}

f32 PlayerBase::getMasterSwordLifeClampedMaybe(
    const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return 0.0f;
    return player->getMasterSwordLifeClamped();
}

bool PlayerBase::isCurrentActionClimbJumpGrab(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player || !player->getRootAi())
        return false;
    return player->getRootAi()->isCurrentAction("よじ登り飛びつき");
}

bool PlayerBase::isHangingOnWallMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->isHangingOnWall();
}

bool PlayerBase::isCurrentActionClimbUpFromHanging(
    const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player || !player->getRootAi())
        return false;
    return player->getRootAi()->isCurrentAction("ぶら下がりからのよじ登り");
}

bool PlayerBase::isCurrentActionSmallStepClimbWallGrab(
    const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player || !player->getRootAi())
        return false;
    return player->getRootAi()->isCurrentAction("小段差よじ登り壁つかみ");
}

bool PlayerBase::x_42(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->_cf4.isOn(2);
}

bool PlayerBase::isOnLadderMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->isOnLadder();
}

bool PlayerBase::isRidingHorse(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return player->isRidingHorse();
}

bool PlayerBase::runeMgrCheckCanUseStasis(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return RuneMgr::instance()->checkIsSelectedRuneAndCanUse(RuneType::Stasis, player);
}

bool PlayerBase::runeMgrCheckCanUseRoundBomb(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return RuneMgr::instance()->checkIsSelectedRuneAndCanUse(RuneType::RoundBomb, player);
}

bool PlayerBase::runeMgrCheckCanUseSquareBomb(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    return RuneMgr::instance()->checkIsSelectedRuneAndCanUse(RuneType::SquareBomb, player);
}

ksys::act::Actor*
PlayerBase::getHeldEquipmentActorMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return nullptr;
    return sead::DynamicCast<ksys::act::Actor>(
        player->mHeldEquipmentLinkMaybe.getProc(nullptr, nullptr));
}

f32 PlayerBase::getWeaponBonusRate(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return 1.0f;
    return player->getWeaponBonusRate();
}

f32 PlayerBase::getSpinAttackAngleMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return 0.0f;
    return player->mSpinAttackAngleMaybe;
}

ksys::act::BaseProc* PlayerBase::getProcChecked() {
    ksys::act::BaseProcMgr::instance()->isAccessingProcSafe(this, nullptr);
    return this;
}

bool PlayerBase::acquireAccessor(ksys::act::BaseProcAccessor* accessor) {
    return accessor->acquire(this);
}

gsys::BoneAccessKey PlayerBase::getModelBoneIndex(s32 idx) {
    return getModel()->searchBone("Root");
}

bool PlayerBase::isBowEquipmentType() {
    return mEquipmentTypeName == sEquipmentTypeNames[int(EquipmentType::Bow)];
}

PlayerBase::EquipmentInfoMaybe::EquipmentInfoMaybe() = default;

}  // namespace uking::act
