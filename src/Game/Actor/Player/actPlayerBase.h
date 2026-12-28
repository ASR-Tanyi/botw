#pragma once

#include <container/seadSafeArray.h>
#include <gfx/seadColor.h>
#include <gsys/gsysModelAccessKey.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include <prim/seadScopedLock.h>
#include <thread/seadCriticalSection.h>
#include "Game/Actor/actCombatActor.h"
#include "Game/RuneMgr.h"
#include "Game/gamePlayerControllerHook.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace uking::act {
struct PlayerInputMaybe;
}

namespace uking {

/// @param action Index of the action that the button is assigned to
bool isPlayerActionButtonTrig(act::PlayerInputMaybe* input, s32 action);
bool isPlayerActionButtonHold(act::PlayerInputMaybe* input, s32 action);

}  // namespace uking

namespace uking::act {

struct AttackInfo;
struct SensorAttackInfo;

// TODO: incomplete
struct PlayerInputMaybe {
    void* _0;
    void* _8;
    u8 _10[0x11e - 0x10];
    /* 0x11e */ sead::BitFlag8 _11e;
};

// TODO: figure out what this is
struct PlayerRagdollMaybe {
    struct Unk1 {
        u8 _0[0x158];
        ksys::act::BaseProcLink link;
    };
    struct Unk2 {
        u8 _0[0x74];
        sead::BitFlag8 _74;
    };

    u8 _0[0xb0];
    /* 0x0b0 */ Unk1* _b0;
    /* 0x0b8 */ Unk2* _b8;
    u8 _c0[0x110 - 0xc0];
    /* 0x110 */ sead::BitFlag16 _110;
};

/// Interface that lets other systems access the player.
class IPlayer {
public:
    virtual bool acquireAccessor(ksys::act::BaseProcAccessor* accessor) = 0;
    virtual void* getControllerBaseMaybe() = 0;
    virtual void m2() {}
    virtual void m3() {}
    virtual void m4() {}
    virtual void getSwordNameOrDefault(sead::BufferedSafeString* name) {}
    virtual void getShieldNameOrDefault(sead::BufferedSafeString* name) {}
    virtual void getBowNameOrDefault(sead::BufferedSafeString* name) {}
    virtual void getArmorNameOrDefault(bool x) = 0;
    virtual ksys::act::WeaponBase* getEquippedSword() = 0;
    virtual ksys::act::WeaponBase* getEquippedShield() = 0;
    virtual ksys::act::WeaponBase* getEquippedBow() = 0;
    virtual ksys::act::Actor* getArmorActor(s32 slot) = 0;
    virtual const PlayerRagdollMaybe* getRagdollMaybe() const = 0;
    virtual PlayerRagdollMaybe* getRagdollMaybe() = 0;
    virtual ksys::act::Actor* getHorseActor() { return nullptr; }
    virtual s32 getEquippedArrowCount() { return 0; }
    virtual s32 m17() { return 0; }
    virtual bool isRidingHorse() = 0;
    virtual bool isDashing() = 0;
    virtual bool isInAir() = 0;
    virtual bool isGroundForEvent() = 0;
    virtual bool isSubjectiveView() = 0;
    virtual bool isSquatting() = 0;
    virtual bool isChargingBowMaybe() = 0;
    virtual bool isBowEquipmentType() = 0;
    virtual bool isSwimming() = 0;
    virtual bool isParagliderOut() = 0;
    virtual bool isKokkoGlideActive() = 0;
    virtual bool isGrabPouchUpperASActive() = 0;
    virtual bool isOnLadder() = 0;
    virtual bool isCutShieldRideMaybe() = 0;
    virtual bool isWaterFallActive() = 0;
    virtual f32 getWaterFallClimbHeightMaybe() = 0;
    virtual void updateArmorEffects() {}
    virtual bool isRidingWeaponOrItemActionMaybe() { return false; }
    virtual f32 getDeltaFrameMaybe() { return 1.0f; }
    virtual bool isJumpButtonTrig() = 0;
    virtual bool isJumpButtonHold() = 0;
    virtual bool isRideAButtonReleaseMaybe() = 0;
    virtual bool isRideLButtonReleaseMaybe() = 0;
    virtual bool isDismountRequestedMaybe() = 0;
    virtual bool isInAirAfterLeavingMountMaybe() = 0;
    virtual bool isInPlayerDeadAI() = 0;
    virtual bool getRiddenMotorcycleVec1178AndFlag(sead::Vector3f* vec) = 0;
    virtual bool isGuardianTargetingPlayerMaybe() = 0;
    virtual bool isIndoorMaybe() = 0;
    virtual bool isInIndoorPaletteAreaMaybe() = 0;
    virtual bool isInNoMotorcycleIndoorAreaMaybe() = 0;
    virtual void setExtraDamageMaybe(s32 damage) {}
    virtual void decreaseStaminaPerSecond(f32 amount) {}
    virtual void decreaseStaminaForAction(f32 amount) {}
    virtual void resetEnergyAutoRecoverInvalidTime() {}
    virtual bool isStaminaExhausted() = 0;
    virtual bool isLifeZero() { return false; }
    virtual bool stillAlive() { return false; }
    virtual bool isDyingOrRespawning() = 0;
    virtual bool isRespawnFadedOutMaybe() = 0;
    virtual bool hasFairy() { return false; }
    virtual bool isHangingOnWall() = 0;
    virtual bool isClimbing() = 0;
    virtual f32 getClimbJumpEnergyRate() { return 1.0f; }
    virtual void requestDisableHeadLookAtMaybe() = 0;
    virtual void showRainSlipperyWallTip() {}
    virtual void showCannotGoAnyFarther() {}
    virtual void showCannotGoAnyFarther2() {}
    virtual bool shouldReleaseClimbMaybe() { return false; }
    virtual bool isInFireContactMaybe() { return false; }
    virtual bool isEnergyBelowTiredValue() { return false; }
    virtual bool isRestartPosUpdatedThisFrameMaybe() = 0;
    virtual const sead::Vector3f& getPlayerPosForPostCalc() = 0;
    virtual u32 m313() = 0;
    virtual void requestAlignToRiderAttachBoneMaybe() = 0;
    virtual f32 getNoiseRate() = 0;
    virtual const sead::Color4f& getDamageColor() = 0;
    virtual f32 getModelOpacityForEquipmentMaybe() = 0;
    virtual f32 getWarpEffectValue() = 0;
    virtual f32 getChemicalIceRatio() = 0;
    virtual bool isInUpdraftMaybe() = 0;
    virtual void setPlayerStateToUnequipAndWait() = 0;
    virtual s32 getCharacterFormIdx() { return 0; }
    virtual s32 getCrouchingCharacterFormIdx() { return 0; }
    virtual ksys::act::BaseProc* getProcChecked() = 0;
};

class PlayerBase : public CombatActor, public IPlayer {
    SEAD_RTTI_OVERRIDE(PlayerBase, CombatActor)
public:
    explicit PlayerBase(const CreateArg& arg);
    ~PlayerBase() override;

    // FIXME: name for x and name+type for y
    void switchEquipment(const sead::SafeString& slot, int frames, int x = -1,
                         const uintptr_t& y = {});

    // FIXME: name for x
    void setExtraLife(s32 extra_life, f32 x);

    // region Accessors for other systems
    static void requestAlphaMaybe(const ksys::act::ActorLinkConstDataAccess& accessor, f32 alpha,
                                  f32 speed);
    /// @return null if the actor is not the player.
    static PlayerBase* getPlayerBaseMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static void setLinkedEnemyMaybe(const ksys::act::ActorLinkConstDataAccess& accessor,
                                    ksys::act::BaseProc* enemy);
    static void requestJustAvoidMaybe(const ksys::act::ActorLinkConstDataAccess& accessor, bool x,
                                      const sead::SafeString& name, ksys::act::BaseProc* attacker);
    static void setExtraEnergy(const ksys::act::ActorLinkConstDataAccess& accessor,
                               f32 extra_energy);
    static void setExtraLife(const ksys::act::ActorLinkConstDataAccess& accessor, f32 extra_life);
    static void setMtx(const ksys::act::ActorLinkConstDataAccess& accessor,
                       const sead::Matrix34f& mtx);
    static bool clearStatusEffectsMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool
    refillStaminaIfEventActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool refillLifeIfEventActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool getAttachedTargetActor(const ksys::act::ActorLinkConstDataAccess& accessor,
                                       ksys::act::ActorLinkConstDataAccess* target);
    static bool getLastDamageAttacker(const ksys::act::ActorLinkConstDataAccess& accessor,
                                      sead::SafeString* name);
    static bool setRestartBuf(const ksys::act::ActorLinkConstDataAccess& accessor,
                              const sead::Vector3f& pos, f32 angle);
    static bool isRidingThisSandSeal(const ksys::act::ActorLinkConstDataAccess& accessor,
                                     ksys::act::Actor* sand_seal);
    static bool getSandSealActor(const ksys::act::ActorLinkConstDataAccess& accessor,
                                 ksys::act::ActorLinkConstDataAccess* sand_seal);
    static bool isArmorSeriesInSlotMaybe(const ksys::act::ActorLinkConstDataAccess& accessor,
                                         u32 slot, const sead::SafeString& series);
    static bool isMainWeaponHitEnemy(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isTouchingRemainsFireMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool reserveParashawlStart(const ksys::act::ActorLinkConstDataAccess& accessor);
    static const sead::Vector3f&
    getPosCopyMagnesis(const ksys::act::ActorLinkConstDataAccess& accessor);
    static const sead::Vector3f&
    getPosCopyMagnesis2(const ksys::act::ActorLinkConstDataAccess& accessor);
    static void getMaskType(const ksys::act::ActorLinkConstDataAccess& accessor,
                            sead::BufferedSafeString* type);
    static void getArmorSeriesType(const ksys::act::ActorLinkConstDataAccess& accessor,
                                   sead::BufferedSafeString* type);
    static void getEnemyTeam(const ksys::act::ActorLinkConstDataAccess& accessor,
                             sead::BufferedSafeString* team);
    static bool isFullArmorSeriesSetMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isEquipedDyedArmor(const ksys::act::ActorLinkConstDataAccess& accessor);
    static s32
    getNumEquippedDyeableArmorsMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isAnyArmorSlotEmpty(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isBowAimCameraActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isFireHeroActive(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isRideJumpingMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isGettingOffHorseMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isGuidedMoveActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool
    isHorseGetOffPastThresholdMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isShieldOrBoardSurfingMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isClimbingStep(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isCameraChaseBlocked(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isDiveMoveActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isSubjectViewActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isRuneScopeActive(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool hasFallenOutOfWorld(const ksys::act::ActorLinkConstDataAccess& accessor);
    static f32 getStopTimerReloadTime(const ksys::act::ActorLinkConstDataAccess& accessor);
    static f32 getStopTimerBlowAngle(const ksys::act::ActorLinkConstDataAccess& accessor);
    static f32 getStopTimerBlowSpeedLimit(const ksys::act::ActorLinkConstDataAccess& accessor);
    static s32
    getStopTimerImpulseMaxCountSmallSword(const ksys::act::ActorLinkConstDataAccess& accessor);
    static s32
    getStopTimerImpulseMaxCountLargeSword(const ksys::act::ActorLinkConstDataAccess& accessor);
    static s32
    getStopTimerImpulseMaxCountSpear(const ksys::act::ActorLinkConstDataAccess& accessor);
    static f32 getAncientAttackRate(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool
    checkAttachedTargetActorFlagsMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool setPlayerStateToUnequipAndWait(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isNoStandSquat(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool forbidComebackMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool
    setGuardianTargetingPlayerMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isBgCrossFoot(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isBgCrossSlideFoot(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isGroundForEvent(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isHitRoof(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isShieldRideOnGround(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isNoShieldDamageFloor(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isOnRaft(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isOnIceMakerBlock(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// @return the enemy that is being attacked with a special attack.
    static const ksys::act::BaseProcLink&
    getSpAttackTarget(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isInWater(const ksys::act::ActorLinkConstDataAccess& accessor);
    static const sead::Vector3f&
    getLookAtPosForCamera(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isSlowStartInterval(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isDead(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isSpinAttackActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isLargeSwordSpinAttack(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isCutTurnActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static f32 getArrowChargeRate(const ksys::act::ActorLinkConstDataAccess& accessor);
    static f32 getBowSlowRateDiam(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isBowEquipmentTypeMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool
    isReloadingOrChargingOrShootingBow(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool
    isPlayingWeaponThrowChargeOrThrowAS(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isAiming(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isThrowingMasterSwordMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isParagliderOut(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool canStartJustAvoidSlowMotion(const ksys::act::ActorLinkConstDataAccess& accessor);
    static s32 getExtraEnergy(const ksys::act::ActorLinkConstDataAccess& accessor);
    static s32 getExtraLife(const ksys::act::ActorLinkConstDataAccess& accessor);
    static f32 getHitSlowRate(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isAttackActionActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isCutReverseActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isWearingNoArmor(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isWearingNoUpperArmor(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isRidingSandSeal(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isShieldSurfing(const ksys::act::ActorLinkConstDataAccess& accessor);
    // FIXME: figure out what this is. Returns -1 while the player is not in this state.
    static s32 x_9(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isPlayerControlActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static f32 getEquippedBowLength(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isInAirMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool
    isPlayingItemEquipOrBombReadyAS(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isCarryingObject(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool
    isDamageOrDeathActionActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isLargeDamageActive(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isBlownOffOrDying(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isSuperJumping(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isClimbingMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isSlopeSliding(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isSwimming(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isIndoorsMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isSquatting(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isSquattingStillMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isDashing(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isDoorPushOpenActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isWaterFallActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool
    isAscendingWaterFallAfterZoraJump(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isXButtonTrigMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isWaterDivingJumpActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isDyingOrRespawning(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isShieldRide(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isCarryingHideBarrel(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isDoingChargeAttack(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isZoomRapidBowEquipped(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isInBowShootState(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isPullSwordFailingMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isSlowTimeActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static s32 getAttackComboCount(const ksys::act::ActorLinkConstDataAccess& accessor);
    static s32 m298_271(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isForceBlowDamageActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isMasterSwordAtFullLife(const ksys::act::ActorLinkConstDataAccess& accessor);
    static f32 getMasterSwordLifeClampedMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isCurrentActionClimbJumpGrab(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isHangingOnWallMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool
    isCurrentActionClimbUpFromHanging(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool
    isCurrentActionSmallStepClimbWallGrab(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool x_42(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isOnLadderMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isRidingHorse(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool runeMgrCheckCanUseStasis(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool runeMgrCheckCanUseRoundBomb(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool runeMgrCheckCanUseSquareBomb(const ksys::act::ActorLinkConstDataAccess& accessor);
    static ksys::act::Actor*
    getHeldEquipmentActorMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static f32 getWeaponBonusRate(const ksys::act::ActorLinkConstDataAccess& accessor);
    static f32 getSpinAttackAngleMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    // endregion

    const sead::SafeString& getEquipmentTypeName(u32 type) const;
    void addPendingStaminaDeltaPerFrame(f32 delta, bool x);

    bool isRidingMotorcycle();
    bool isSlowTime();
    bool isYButtonTrig();
    bool isAButtonHold();
    bool x_50();
    bool x_51();
    bool isRightStickButtonTrig();
    bool isMotorcycleAButtonHold();
    bool canTalkWhileRidingMotorcycleMaybe();
    bool isMotorcycleBButtonTrig();
    bool isMotorcycleBButtonHold();
    bool isMotorcycleJumpButtonPressed();
    bool isRButtonTrig();
    bool isRButtonHold();
    bool isDpadDownHold();
    void saveAndClearFrameFlagsMaybe();
    bool isRidingMountFastMaybe();
    void markEquipSlotChangedByActorProfile(const sead::SafeString& actor_name);
    const sead::SafeString& getEquipNodeNameMaybe(s32 weapon_idx);
    bool isCameraRuneViewfinderActiveMaybe();
    void clearSlowTimeRequester();
    bool getSlowTimeRequesterLink(ksys::act::BaseProcLink* link);
    void setNewPlayerMtx(const sead::Matrix34f& mtx);
    void addPendingLifeDelta(s32 delta);
    void addPendingLifeDeltaMaxLife();
    s32 getStaminaTiredState(f32 stamina);
    void addStaminaDelta(f32 delta);
    void addPendingStaminaDeltaMaxStamina();
    void fillPlayerStaminaToMax();
    bool canStartEvent();
    s32 getAttackCutType();
    void clearStatusEffectValues(bool keep_extra);
    void setItemVel(s32 level, f32 time);
    void setItemSwimVel(s32 level, f32 time);
    void setItemClimbVel(s32 level, f32 time);
    void setExtraEnergy(f32 extra_energy, f32 time);
    void setItemAttack(s32 level, f32 time);
    void setItemDefence(s32 level, f32 time);
    void setItemHotLevelAdd(s32 level, f32 time);
    void setItemColdResistLevelAdd(s32 level, f32 time);
    void setItemBurnLevelAdd(s32 level, f32 time);
    void setItemFreezeLevelAdd(s32 level, f32 time);
    void setItemElectricLevelAdd(s32 level, f32 time);
    void setItemLightningLevelAdd(s32 level, f32 time);
    void setItemNoise(s32 level, f32 time);
    void setWarpEffectValue(f32 value);
    bool x_2();
    bool hasSensorAttackInfo();
    bool hasAttackInfo();
    bool isStunnedMaybe();
    bool isSensorAttackInfoFlag2SetMaybe();
    SensorAttackInfo* getFirstSensorAttackInfo();
    AttackInfo* getFirstAttackInfo();
    bool isEquipChangeBlocked();
    bool isEventActiveMaybe();
    bool isInHoldBlockingState();
    bool x_52();
    bool checkCanUseRuneCommon();
    bool checkCanUseMagnesis();
    bool checkCanUseRemoteBomb();
    bool checkCanUseCamera();
    bool checkCanUseMotorcycle();
    bool checkCanUseAmiibo();
    bool isRidingRideableWithFlag400();
    bool runeMgrCheckCanUseRoundBomb();
    bool runeMgrCheckCanUseSquareBomb();
    bool runeMgrCheckCanUseMagnesis();
    bool runeMgrCheckCanUseCryonis();
    bool runeMgrCheckCanUseCamera();
    bool runeMgrCheckIsCameraSelected();
    bool isInWaterMaybe();
    bool x_53();
    bool isRuneAiming();
    bool isRuneUseTriggered();
    bool isAmiiboRuneActiveMaybe();
    void setAwarenessSourceDisabled(bool disabled);
    s32 getFireResistantLevel();
    bool isFireResistantLevel3();
    bool hasActiveChemicalStatusEffect();
    bool isChemicalElementEffectActive();
    f32 getRemoteBombReloadTime();

    void onMaxPositionExceeded(ksys::phys::RigidBody* body) override;

    bool m140() override { return _cf0.isOn(0x2000000) || isReloadingOrChargingOrShootingBow(); }

    // FIXME: figure out the remaining names
    bool isRidingHorse() override;
    bool isDashing() override { return _c40.isOn(0x2); }
    bool isBowEquipmentType() override;
    virtual bool isReloadingOrChargingOrShootingBow() { return false; }
    virtual bool isPlayingWeaponThrowChargeOrThrowAS() { return false; }
    virtual bool isPlayingWeaponThrowAS() { return false; }
    virtual bool isPlayingHorseBowEndUpperAS() { return false; }
    bool isChargingBowMaybe() override { return _c50.isOn(0x80); }
    bool isHangingOnWall() override { return _cec.isOn(0x40); }
    bool isClimbing() override { return _cec.isOn(0x80); }
    bool isOnLadder() override { return _cf0.isOn(0x200000); }
    bool isSwimming() override { return _cec.isOn(0x400); }
    virtual bool isSwimDashActive() { return _cec.isOn(0x800); }
    virtual bool isDiveMoveActive() { return _cf0.isOn(0x2000); }
    bool isWaterFallActive() override { return _cf0.isOn(0x4000); }
    f32 getWaterFallClimbHeightMaybe() override { return mWaterFallClimbHeightMaybe; }
    virtual bool isShieldRide() { return _cf0.isOn(0x10000); }
    bool isParagliderOut() override { return _cec.isOn(0x8000); }
    virtual bool isParagliderLanding() { return _cf8.isOn(0x10); }
    bool isKokkoGlideActive() override { return _cec.isOn(0x10000); }
    bool isCutShieldRideMaybe() override { return _cf0.isOn(0x1000000); }
    virtual bool isNoShieldDamageFloor() { return false; }
    bool isSquatting() override { return _cec.isOn(0x4); }
    bool isInAir() override { return _cec.isOn(0x2); }
    virtual bool isCaught() { return _cec.isOn(0x4000000); }
    bool isSubjectiveView() override {
        return _cf0.isOn(0x80000) || RuneMgr::instance()->isScopeActiveMaybe();
    }
    bool isGrabPouchUpperASActive() override { return false; }
    bool isDyingOrRespawning() override { return _cf4.isOn(0x100); }
    virtual bool isBlownOffOrDying() { return _cf4.isOn(0x900); }
    bool isRespawnFadedOutMaybe() override { return _cf4.isOn(0x400); }
    virtual bool isLargeDamageBlownOff() { return _cf4.isOn(0x800); }
    virtual bool m208() { return false; }
    bool isIndoorMaybe() override { return _c48.isOn(0x4); }
    bool isInIndoorPaletteAreaMaybe() override { return _c48.isOn(0x10); }
    bool isInNoMotorcycleIndoorAreaMaybe() override { return _c48.isOn(0x20); }
    virtual bool isCameraChaseBlocked() { return _cf4.isOn(0x1000); }
    virtual bool isMasterSwordEquipped() { return false; }
    virtual bool m214() { return false; }
    virtual bool m215() { return false; }
    virtual bool armorEffectHasWakeWindEffect() { return false; }
    virtual bool m217() { return false; }
    virtual bool m218() { return false; }
    virtual bool m219() { return false; }
    bool isRestartPosUpdatedThisFrameMaybe() override { return _c48.isOn(0x20000); }
    bool isInAirAfterLeavingMountMaybe() override { return _c4c.isOn(0x1000); }
    bool isInPlayerDeadAI() override { return _c4c.isOn(0x40000); }
    bool getRiddenMotorcycleVec1178AndFlag(sead::Vector3f* vec) override;
    virtual bool isDoingChargeAttack() { return false; }
    virtual bool isPlayingWeaponEquipAS() { return false; }
    virtual bool isPlayingItemEquipOrBombReadyAS() { return false; }
    virtual bool isHoldingKatana() { return false; }
    virtual void releaseCarriedObject(bool x) {}
    virtual void stopSlowTime() {}
    virtual bool m230() { return false; }
    virtual f32 getWeaponBonusRate() { return 1.0f; }
    virtual f32 getAncientAttackRate() { return 1.0f; }
    virtual f32 getWeaponBrakeRate(bool x) { return 1.0f; }
    virtual s32 getUpperUseMantleType() { return 0; }
    virtual f32 getTemperature() { return 0.0f; }
    virtual f32 getBoneAttackRate() { return 1.0f; }
    bool isJumpButtonTrig() override { return isPlayerActionButtonTrig(mInputMaybe, 2); }
    bool isJumpButtonHold() override { return isPlayerActionButtonHold(mInputMaybe, 2); }
    bool isRideAButtonReleaseMaybe() override;
    bool isRideLButtonReleaseMaybe() override;
    virtual bool m241() { return true; }
    virtual bool m242() { return false; }
    virtual bool isReloadingOrChargingBow() { return false; }
    virtual const sead::Vector3f& getAimDir() { return sead::Vector3f::zero; }
    virtual const sead::Vector3f& getPosCopyMagnesis3() { return sead::Vector3f::zero; }
    virtual const sead::Vector3f& getPosCopyMagnesis() { return sead::Vector3f::zero; }
    virtual const sead::Vector3f& m247() { return sead::Vector3f::zero; }
    virtual f32 getEquippedBowLength() { return 0.0f; }
    virtual s32 m249() { return 0; }
    virtual const sead::Vector3f& m250() { return sead::Vector3f::zero; }
    virtual const sead::Vector3f& m251() { return sead::Vector3f::zero; }
    virtual const sead::Vector3f& m252() { return sead::Vector3f::zero; }
    virtual const sead::Vector3f& m253() { return sead::Vector3f::zero; }
    virtual s32 m254() { return 0; }
    virtual const sead::Vector3f& m255() { return sead::Vector3f::zero; }
    virtual bool isItemOrBombStartASPlaying() { return false; }
    virtual bool isItemStartASPlaying() { return false; }
    virtual bool getClimbMoveAngle(f32* angle) { return false; }
    void requestDisableHeadLookAtMaybe() override { _c50.set(0x400000); }
    virtual s32 m260() { return 0; }
    virtual bool getLadderMoveAngle(f32* angle) { return false; }
    bool isGroundForEvent() override;
    const PlayerRagdollMaybe* getRagdollMaybe() const override { return nullptr; }
    PlayerRagdollMaybe* getRagdollMaybe() override { return nullptr; }
    virtual const sead::Vector3f& m265() { return sead::Vector3f::zero; }
    virtual void switchEquipmentForEvent(const sead::SafeString& slot, s32 frames);
    virtual void m267() {}
    virtual bool isWeaponEquipped() { return false; }
    virtual bool isShieldEquipped() { return false; }
    virtual bool isBowEquipped() { return false; }
    virtual s32 getWeaponType() { return mWeaponType; }
    void getArmorNameOrDefault(bool x) override {}
    ksys::act::WeaponBase* getEquippedSword() override { return nullptr; }
    ksys::act::WeaponBase* getEquippedShield() override { return nullptr; }
    ksys::act::WeaponBase* getEquippedBow() override { return nullptr; }
    ksys::act::Actor* getArmorActor(s32 slot) override { return nullptr; }
    virtual void acquireArmorActor(ksys::act::BaseProcAccessor* accessor, s32 slot) {}
    virtual s32 getArmorDyeColor(bool x) { return -1; }
    virtual s32 getNumEquippedDyeableArmors() { return 0; }
    virtual bool isAnyArmorSlotEmpty() { return false; }
    virtual bool isEquippedDyedArmor() { return false; }
    virtual void getArmorSeriesType(sead::SafeString* type) {}
    virtual void getEnemyTeam(sead::SafeString* team) {}
    virtual bool isFullArmorSeriesSet() { return false; }
    virtual bool isArmorSeriesInSlot(u32 slot, const sead::SafeString& series) { return false; }
    virtual void getMaskType(sead::SafeString* type) {}
    virtual bool isUnequipping() { return false; }
    virtual s32 getRiddenHorseGear() { return 0; }
    virtual s32 getRiddenMountEffectiveGear() { return 0; }
    virtual bool isRiddenMountAccelerating() { return false; }
    virtual s32 getRiddenAnimalType() { return 0; }
    bool isDismountRequestedMaybe() override { return _c40.isOn(0x80000000); }
    virtual bool canTalkToNpcWhileRiding();
    virtual bool canAwakeNpcWhileRidingMaybe();
    virtual bool m295() { return false; }
    virtual s32 m296() { return 0; }
    virtual s32 getAttackComboCount() { return 0; }
    virtual s32 m298(s32 weapon_type) { return 0; }
    bool isGuardianTargetingPlayerMaybe() override { return _c44.isOn(0x4); }
    virtual f32 m300() { return 1.0f; }
    virtual f32 getArrowChargeRate() { return 1.0f; }
    virtual bool isInBowShootState() { return false; }
    virtual bool m303() { return false; }
    virtual bool isMasterSwordAtFullLife() { return false; }
    virtual f32 getMasterSwordLifeClamped() { return 0.0f; }
    bool isStaminaExhausted() override { return false; }
    void setPlayerStateToUnequipAndWait() override {
        const auto lock = sead::makeScopedLock(_c58);
        _c98.set(0x40);
    }
    void requestAlignToRiderAttachBoneMaybe() override;
    virtual void setModelOpacityWithEquipment(f32 opacity) {}
    virtual void approachModelOpacity(f32 opacity) {}
    virtual void setActorFlag2_20WithEquipment(bool on) {}
    virtual gsys::BoneAccessKey getModelBoneIndex(s32 idx);
    u32 m313() override {
        // The pointer is truncated.
        return static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    }
    const sead::Color4f& getDamageColor() override { return mDamageColor; }
    f32 getModelOpacityForEquipmentMaybe() override { return m139(); }
    f32 getWarpEffectValue() override { return mWarpEffect.value; }
    f32 getChemicalIceRatio() override;
    virtual void m318() {}
    f32 getNoiseRate() override { return 1.0f; }
    virtual f32 getStatusEffectSpeed() { return 1.0f; }
    virtual s32 getExtraLife() { return 0; }
    virtual s32 getExtraEnergy() { return 0; }
    virtual void applyPendingStatusEffects() {}
    virtual void setExtraLife(s32 extra_life) {}
    virtual void setExtraEnergy(f32 extra_energy) {}
    virtual f32 getHotTemperatureLimit() { return 0.0f; }
    virtual f32 getResistColdVal() { return 0.0f; }
    virtual bool isFireHeroActive() { return false; }
    virtual bool isRevivalFairyActive(ksys::act::ActorLinkConstDataAccess* accessor) {
        return false;
    }
    virtual bool isZoraHeroActive(ksys::act::ActorLinkConstDataAccess* accessor) { return false; }
    virtual bool canUseRevaliGale(ksys::act::ActorLinkConstDataAccess* accessor) { return false; }
    virtual bool canUseDarukProtection(ksys::act::ActorLinkConstDataAccess* accessor) {
        return false;
    }
    virtual bool canUseUrbosaFury(ksys::act::ActorLinkConstDataAccess* accessor) { return false; }
    virtual bool canUseMiphaGrace(ksys::act::ActorLinkConstDataAccess* accessor) { return false; }
    virtual f32 getWindSupportTime() { return 0.0f; }
    virtual f32 getFireSupportTime() { return 0.0f; }
    virtual f32 getElectricSupportTime() { return 0.0f; }
    virtual f32 getWaterSupportTime() { return 0.0f; }
    virtual f32 getWindSupportTimerRate() { return 1.0f; }
    virtual f32 getFireSupportTimerRate() { return 1.0f; }
    virtual f32 getElectricSupportTimerRate() { return 1.0f; }
    virtual f32 getWaterSupportTimerRate() { return 1.0f; }
    virtual s32 m343() { return 0; }
    virtual s32 m344() { return 0; }
    virtual s32 m345() { return 0; }
    virtual void updateSupportTimerRates() {}
    virtual bool isDarukProtectionEnabled() { return false; }
    virtual bool m348() { return false; }
    const sead::Vector3f& getPlayerPosForPostCalc() override;
    virtual f32 getNoDeathDamage() { return 0.0f; }
    virtual const ksys::act::BaseProcLink& getSpAttackTarget() {
        return ksys::act::getDummyBaseProcLink();
    }
    virtual bool m352() { return false; }
    bool isInUpdraftMaybe() override { return false; }
    virtual f32 getAtkMultiplier() { return 1.0f; }
    bool acquireAccessor(ksys::act::BaseProcAccessor* accessor) override;
    ksys::act::BaseProc* getProcChecked() override;
    virtual const sead::Vector3f& getPosCopy() { return mPos; }
    void* getControllerBaseMaybe() override { return mInputMaybe ? &mInputMaybe->_8 : nullptr; }
    virtual bool m359() { return false; }

    struct Flags {
        sead::BitFlag32 _0;
        sead::BitFlag32 _4;
        sead::BitFlag32 _8;
    };

    // These are set by other threads and handled when the player is updated.
    struct FlagRequest {
        sead::CriticalSection cs;
        bool requested = false;
    };
    template <typename T>
    struct StatusEffect {
        T value;
        f32 time;
    };
    struct ItemEffects {
        StatusEffect<s32> attack;
        StatusEffect<s32> defence;
        StatusEffect<s32> hot_level;
        StatusEffect<s32> cold_resist_level;
        StatusEffect<s32> burn_level;
        StatusEffect<s32> freeze_level;
        StatusEffect<s32> electric_level;
        StatusEffect<s32> lightning_level;
        StatusEffect<s32> noise;
    };
    struct StatusEffectRequest {
        sead::CriticalSection cs;
        /* 0x40 */ StatusEffect<f32> vel{1, 0};
        /* 0x48 */ StatusEffect<f32> swim_vel{1, 0};
        /* 0x50 */ StatusEffect<f32> climb_vel{1, 0};
        /* 0x58 */ StatusEffect<s32> extra_life{};
        /* 0x60 */ StatusEffect<f32> extra_energy{};
        /* 0x68 */ ItemEffects items{};
    };
    struct JustAvoidRequest {
        sead::CriticalSection cs;
        bool requested = false;
        ksys::act::BaseProcLink attacker;
        sead::FixedSafeString<32> name;
    };
    struct LinkRequest {
        sead::CriticalSection cs;
        ksys::act::BaseProcLink link;
    };
    struct RateRequest {
        sead::CriticalSection cs;
        f32 rate = 0.0f;
    };
    struct WarpEffect {
        sead::CriticalSection cs;
        bool requested = false;
        f32 value = 0.0f;
    };
    struct RestartRequest {
        sead::CriticalSection cs;
        bool requested = false;
        sead::Vector3f pos = sead::Vector3f::zero;
        f32 angle = 0.0f;
    };
    struct AlphaRequest {
        sead::CriticalSection cs;
        bool requested = false;
        f32 alpha = 1.0f;
        f32 speed = 0.0f;
    };
    struct MtxRequest {
        sead::CriticalSection cs;
        sead::Matrix34f mtx;
    };

    // TODO: figure out what this is
    struct EquipmentInfoMaybe {
        EquipmentInfoMaybe();

        /* 0x000 */ sead::FixedSafeString<64> _0;
        /* 0x058 */ sead::FixedSafeString<64> _58;
        /* 0x0b0 */ sead::SafeArray<sead::FixedSafeString<64>, 4> _b0;
        /* 0x210 */ u64 _210 = 0;
        /* 0x218 */ s32 _218 = 0;
        /* 0x21c */ s32 _21c = -1;
        /* 0x220 */ s32 _220 = -1;
        /* 0x224 */ s32 _224 = -1;
        /* 0x228 */ bool _228 = false;
        /* 0x229 */ bool _229 = false;
        /* 0x22a */ bool _22a = false;
        /* 0x22c */ sead::Vector3f _22c{0, 0, 0};
        /* 0x238 */ sead::Vector3f _238{0, 0, 0};
    };
    KSYS_CHECK_SIZE_NX150(EquipmentInfoMaybe, 0x248);

    // TODO: figure out what the members are and make them private.
    /* 0x0c40 */ sead::BitFlag32 _c40;
    /* 0x0c44 */ sead::BitFlag32 _c44;
    /* 0x0c48 */ sead::BitFlag32 _c48;
    /* 0x0c4c */ sead::BitFlag32 _c4c;
    /* 0x0c50 */ sead::BitFlag64 _c50;
    /* 0x0c58 */ sead::CriticalSection _c58;
    /* 0x0c98 */ sead::BitFlag32 _c98;
    /* 0x0ca0 */ sead::CriticalSection _ca0;
    /* 0x0ce0 */ sead::BitFlag32 _ce0;
    /* 0x0ce4 */ u8 _ce4[0xce8 - 0xce4];
    /* 0x0ce8 */ s32 _ce8 = 0;
    /* 0x0cec */ sead::BitFlag32 _cec;
    /* 0x0cf0 */ sead::BitFlag32 _cf0;
    /* 0x0cf4 */ sead::BitFlag32 _cf4;
    /* 0x0cf8 */ sead::BitFlag32 _cf8;
    /* 0x0cfc */ sead::BitFlag32 _cfc;
    /* 0x0d00 */ sead::BitFlag32 _d00;
    /* 0x0d04 */ Flags _d04;
    /* 0x0d10 */ bool _d10 = false;
    /* 0x0d11 */ bool _d11 = false;
    /* 0x0d12 */ bool _d12 = false;
    /* 0x0d13 */ bool _d13 = false;
    /* 0x0d14 */ bool _d14 = false;
    /* 0x0d18 */ s32 _d18 = -1;
    /* 0x0d1c */ bool _d1c = false;
    /* 0x0d1d */ bool _d1d = false;
    /* 0x0d20 */ s32 _d20 = -1;
    /* 0x0d24 */ s32 mWeaponType = 0;
    /* 0x0d28 */ u8 _d28 = 3;
    /* 0x0d30 */ sead::FixedSafeString<32> mEquipmentTypeName;
    /* 0x0d68 */ sead::FixedSafeString<32> mPrevEquipmentTypeNameMaybe;
    /* 0x0da0 */ sead::FixedSafeString<64> mLastDamageAttackerName{"None"};
    /* 0x0df8 */ sead::FixedSafeString<64> _df8{"None"};
    /* 0x0e50 */ f32 _e50 = 0;
    /* 0x0e54 */ f32 mSpinAttackAngleMaybe = 0;
    /* 0x0e58 */ f32 mWaterFallClimbHeightMaybe = 0;
    /* 0x0e5c */ s32 mExtraDamageMaybe = 0;
    /* 0x0e60 */ sead::Color4f mDamageColor{0, 0, 0, 0};
    /* 0x0e70 */ sead::SafeArray<s32, 3> mPendingLifeDeltas;
    /* 0x0e7c */ sead::SafeArray<f32, 3> mPendingStaminaDeltas;
    /* 0x0e88 */ ksys::act::BaseProcLink mHeldEquipmentLinkMaybe;
    /* 0x0e98 */ ksys::act::BaseProcLink mSandSealLink;
    /* 0x0ea8 */ ksys::act::BaseProcLink _ea8;
    /* 0x0eb8 */ sead::CriticalSection _eb8;
    /* 0x0ef8 */ EquipmentInfoMaybe _ef8;
    /* 0x1140 */ StatusEffectRequest mStatusEffectRequest;
    /* 0x11f0 */ FlagRequest _11f0;
    /* 0x1238 */ JustAvoidRequest mJustAvoidRequest;
    /* 0x12c8 */ FlagRequest _12c8;
    /* 0x1310 */ FlagRequest _1310;
    /* 0x1358 */ FlagRequest mParashawlStartRequest;
    /* 0x13a0 */ FlagRequest mWeaponChangeRequest;
    /* 0x13e8 */ FlagRequest mShieldChangeRequest;
    /* 0x1430 */ FlagRequest mBowChangeRequest;
    /* 0x1478 */ FlagRequest mAlignToRiderAttachBoneRequest;
    /* 0x14c0 */ bool _14c0 = false;
    /* 0x14c4 */ sead::Vector3f _14c4{0, 0, 0};
    /* 0x14d0 */ sead::Vector3f _14d0{0, 0, 0};
    /* 0x14e0 */ LinkRequest _14e0;
    /* 0x1530 */ LinkRequest mLinkedEnemy;
    /* 0x1580 */ RateRequest _1580;
    /* 0x15c8 */ RateRequest _15c8;
    /* 0x1610 */ WarpEffect mWarpEffect;
    /* 0x1658 */ RestartRequest mRestartRequest;
    /* 0x16b0 */ AlphaRequest mAlphaRequest;
    /* 0x1700 */ MtxRequest mMtxRequest;
    /* 0x1770 */ sead::Vector3f mPos{0, 0, 0};
    /* 0x177c */ sead::Vector3f _177c{0, 0, 0};
    /* 0x1788 */ sead::Vector3f _1788{0, 0, 0};
    /* 0x1794 */ sead::Vector3f _1794{0, 0, 0};
    /* 0x17a0 */ sead::Vector3f mCameraLookAtPos{0, 0, 0};
    /* 0x17b0 */ u8 _17b0[0x17d0 - 0x17b0];
    /* 0x17d0 */ PlayerInputMaybe* mInputMaybe = nullptr;
    /* 0x17d8 */ PlayerControllerHookMaybe mControllerHook;
};
KSYS_CHECK_SIZE_NX150(PlayerBase, 0x17f0);

/// @return the index of the weapon slot that a weapon is equipped in, or 4 if there is no weapon.
s32 getEquipSlotFromWeaponActor(ksys::act::BaseProc* weapon);
s32 getEquipSlotFromWeaponAcc(const ksys::act::ActorLinkConstDataAccess& accessor);

}  // namespace uking::act
