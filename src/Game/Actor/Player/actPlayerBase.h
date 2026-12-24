#pragma once

#include <prim/seadSafeString.h>
#include "Game/Actor/actCombatActor.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace uking::act {

// TODO: incomplete
class PlayerBase : public CombatActor {
    SEAD_RTTI_OVERRIDE(PlayerBase, CombatActor)
public:
    // FIXME: name for x and name+type for y
    void switchEquipment(const sead::SafeString& slot, int frames, int x = -1,
                         const uintptr_t& y = {});

    // FIXME: name for x
    void setExtraLife(s32 extra_life, f32 x);

    static bool isSlowStartInterval(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isGroundForEvent(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isRidingHorse(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isDead(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isDamageOrDeathActionActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isClimbingMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isOnLadderMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// @return the enemy that is being attacked with a special attack.
    static const ksys::act::BaseProcLink&
    getSpAttackTarget(const ksys::act::ActorLinkConstDataAccess& accessor);
    // FIXME: figure out what this is. Returns -1 while the player is not in this state.
    static s32 x_9(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isLargeDamageActive(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isSlowTimeActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool setPlayerStateToUnequipAndWait(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool setLinkedEnemyMaybe(const ksys::act::ActorLinkConstDataAccess& accessor,
                                    ksys::act::BaseProc* enemy);
    static bool reserveParashawlStart(const ksys::act::ActorLinkConstDataAccess& accessor);

    static const sead::SafeString& getEquipmentTypeName(s32 type);
    void addPendingStaminaDeltaPerFrame(f32 delta, bool x);

    bool isRidingMotorcycle();

    // FIXME: figure out the remaining return types, parameters and names
    virtual bool isRidingHorse();
    virtual void m178();
    virtual bool isBowEquipmentType();
    virtual bool isReloadingOrChargingOrShootingBow();
    virtual bool isPlayingWeaponThrowChargeOrThrowAS();
    virtual bool isPlayingWeaponThrowAS();
    virtual bool isPlayingHorseBowEndUpperAS();
    virtual void m184();
    virtual bool isHangingOnWall();
    virtual bool isClimbing();
    virtual bool isOnLadder();
    virtual bool isSwimming();
    virtual bool isSwimDashActive();
    virtual bool isDiveMoveActive();
    virtual bool isWaterFallActive();
    virtual void m192();
    virtual bool isShieldRide();
    virtual bool isParagliderOut();
    virtual bool isParagliderLanding();
    virtual bool isKokkoGlideActive();
    virtual void m197();
    virtual bool isNoShieldDamageFloor();
    virtual bool isSquatting();
    virtual bool isInAir();
    virtual bool isCaught();
    virtual bool isSubjectiveView();
    virtual bool isGrabPouchUpperASActive();
    virtual bool isDyingOrRespawning();
    virtual bool isBlownOffOrDying();
    virtual bool isRespawnFadedOutMaybe();
    virtual bool isLargeDamageBlownOff();
    virtual void m208();
    virtual void m209();
    virtual void m210();
    virtual void m211();
    virtual bool isCameraChaseBlocked();
    virtual bool isMasterSwordEquipped();
    virtual void m214();
    virtual void m215();
    virtual void armorEffectHasWakeWindEffect();
    virtual void m217();
    virtual void m218();
    virtual void m219();
    virtual void m220();
    virtual void m221();
    virtual bool isInPlayerDeadAI();
    virtual void getRiddenMotorcycleVec1178AndFlag();
    virtual bool isDoingChargeAttack();
    virtual bool isPlayingWeaponEquipAS();
    virtual bool isPlayingItemEquipOrBombReadyAS();
    virtual bool isHoldingKatana();
    virtual void releaseCarriedObject(bool x);
    virtual void stopSlowTime();
    virtual void m230();
    virtual f32 getWeaponBonusRate();
    virtual f32 getAncientAttackRate();
    virtual f32 getWeaponBrakeRate();
    virtual void getUpperUseMantleType();
    virtual void getTemperature();
    virtual void getBoneAttackRate();
    virtual bool isJumpButtonTrig();
    virtual bool isJumpButtonHold();
    virtual void m239();
    virtual void m240();
    virtual void m241();
    virtual void m242();
    virtual bool isReloadingOrChargingBow();
    virtual void getAimDir();
    virtual void getPosCopyMagnesis3();
    virtual void getPosCopyMagnesis();
    virtual void m247();
    virtual f32 getEquippedBowLength();
    virtual void m249();
    virtual void m250();
    virtual void m251();
    virtual void m252();
    virtual void m253();
    virtual void m254();
    virtual void m255();
    virtual bool isItemOrBombStartASPlaying();
    virtual bool isItemStartASPlaying();
    virtual f32 getClimbMoveAngle();
    virtual void m259();
    virtual void m260();
    virtual f32 getLadderMoveAngle();
    virtual bool isGroundForEvent();
    virtual void getAttachedTargetActor2();
    virtual void getAttachedTargetActor();
    virtual void m265();
    virtual void switchEquipmentForEvent();
    virtual void m267();
    virtual bool isWeaponEquipped();
    virtual bool isShieldEquipped();
    virtual bool isBowEquipped();
    virtual void getWeaponType();
    virtual void getArmorNameOrDefault();
    virtual void getEquippedSword();
    virtual void getEquippedShield();
    virtual void getEquippedBow();
    virtual void getArmorActor();
    virtual void acquireArmorActor();
    virtual void getArmorDyeColor();
    virtual void getNumEquippedDyeableArmors();
    virtual bool isAnyArmorSlotEmpty();
    virtual bool isEquippedDyedArmor();
    virtual void getArmorSeriesType();
    virtual void getEnemyTeam();
    virtual bool isFullArmorSeriesSet();
    virtual bool isArmorSeriesInSlot();
    virtual void getMaskType();
    virtual bool isUnequipping();
    virtual void getRiddenHorseGear();
    virtual void getRiddenMountEffectiveGear();
    virtual bool isRiddenMountAccelerating();
    virtual void getRiddenAnimalType();
    virtual void m292();
    virtual bool canTalkToNpcWhileRiding();
    virtual void m294();
    virtual void m295();
    virtual void m296();
    virtual void getAttackComboCount();
    virtual void m298();
    virtual void m299();
    virtual void m300();
    virtual f32 getArrowChargeRate();
    virtual bool isInBowShootState();
    virtual void m303();
    virtual bool isMasterSwordAtFullLife();
    virtual void getMasterSwordLifeClamped();
    virtual bool isStaminaExhausted();
    virtual void setPlayerStateToUnequipAndWait();
    virtual void m308();
    virtual void setModelOpacityWithEquipment();
    virtual void approachModelOpacity();
    virtual void setActorFlag2_20WithEquipment();
    virtual void getModelBoneIndex();
    virtual void m313();
    virtual void getDamageColor();
    virtual f32 getModelOpacityForEquipmentMaybe();
    virtual f32 getWarpEffectValue();
    virtual f32 getChemicalIceRatio();
    virtual void m318();
    virtual f32 getNoiseRate();
    virtual f32 getStatusEffectSpeed();
    virtual void getExtraLife();
    virtual void getExtraEnergy();
    virtual void applyPendingStatusEffects();
    virtual void m324();
    virtual void m325();
    virtual void getHotTemperatureLimit();
    virtual void getResistColdVal();
    virtual bool isFireHeroActive();
    virtual bool isRevivalFairyActive();
    virtual bool isZoraHeroActive();
    virtual bool canUseRevaliGale();
    virtual bool canUseDarukProtection();
    virtual bool canUseUrbosaFury();
    virtual bool canUseMiphaGrace();
    virtual void getWindSupportTime();
    virtual void getFireSupportTime();
    virtual void getElectricSupportTime();
    virtual void getWaterSupportTime();
    virtual void getWindSupportTimerRate();
    virtual void getFireSupportTimerRate();
    virtual void getElectricSupportTimerRate();
    virtual void getWaterSupportTimerRate();
    virtual void m343();
    virtual void m344();
    virtual void m345();
    virtual void updateSupportTimerRates();
    virtual bool isDarukProtectionEnabled();
    virtual void m348();
    virtual void getPlayerPosForPostCalc();
    virtual void getNoDeathDamage();
    virtual void getSpAttackTarget();
    virtual void m352();
    virtual void m353();
    virtual void getAtkMultiplier();
    virtual void acquireAccessor();
    virtual void getBaseProcChecked();
    virtual void getPosCopy();
    virtual void m358();
    virtual void m359();
    virtual void m360();
    virtual bool hasFairy();
    virtual void equipCreatedEquipmentActors();
    virtual void recreateEquipmentActors();
    virtual f32 getClimbJumpEnergyRate();
    virtual bool shouldReleaseClimbMaybe();
    virtual void showRainSlipperyWallTip();
    virtual void showCannotGoAnyFarther();
    virtual void showCannotGoAnyFarther2();
    virtual void m369();
    virtual void decreaseStaminaPerSecond(f32 amount);
    virtual void decreaseStaminaForAction(f32 amount);
    virtual void resetEnergyAutoRecoverInvalidTime();
    virtual bool isEnergyBelowTiredValue();
    virtual bool isLifeZero();
    virtual void stillAlive();
    virtual bool isInFireContactMaybe();
    virtual void updateArmorEffects();
    virtual void getEquippedArrowCount();
    virtual void getSwordNameOrDefault();
    virtual void getShieldNameOrDefault();
    virtual void getBowNameOrDefault();
    virtual void getHorseActor();
    virtual void m383();
    virtual void m384();
    virtual void m385();
    virtual void m386();
};

}  // namespace uking::act
