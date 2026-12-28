#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadColor.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

namespace uking::act {
struct PlayerRagdollMaybe;
}

namespace ksys::act {

class Actor;
class BaseProc;
class BaseProcAccessor;
class WeaponBase;

/// Interface that lets other systems access the player.
class PlayerLink {
public:
    virtual bool acquireAccessor(BaseProcAccessor* accessor) = 0;
    virtual void* getControllerBaseMaybe() = 0;
    virtual void m2() {}
    virtual void m3() {}
    virtual void m4() {}
    virtual void getSwordNameOrDefault(sead::BufferedSafeString* name) {}
    virtual void getShieldNameOrDefault(sead::BufferedSafeString* name) {}
    virtual void getBowNameOrDefault(sead::BufferedSafeString* name) {}
    virtual void getArmorNameOrDefault(bool x) = 0;
    virtual WeaponBase* getEquippedSword() = 0;
    virtual WeaponBase* getEquippedShield() = 0;
    virtual WeaponBase* getEquippedBow() = 0;
    virtual Actor* getArmorActor(s32 slot) = 0;
    virtual const uking::act::PlayerRagdollMaybe* getRagdollMaybe() const = 0;
    virtual uking::act::PlayerRagdollMaybe* getRagdollMaybe() = 0;
    virtual Actor* getHorseActor() { return nullptr; }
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
    virtual BaseProc* getProcChecked() = 0;
};

}  // namespace ksys::act
