#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>

namespace ksys {
class Message;
}

namespace ksys::act {
class Actor;
class BaseProcHandle;
class BaseProcLink;
class BoneControlSpine;
class DamageCallback;
class WeaponBase;
struct WeaponDropOption;
}  // namespace ksys::act

namespace ksys::act::ai {
struct InlineParamPack;
}

namespace ksys::phys {
class CharacterController;
class RigidBody;
}  // namespace ksys::phys

namespace ksys::as {
struct ASEventInfo;
}

namespace uking::act {
class MessageSender;
class DamageManagerBase;
struct NavSearchControl;
class NoticedActorLinks;
class RearmingAttentionBinder;
class Weapon;
struct WeaponActionRequest;
struct WeaponAttackRequest;
}  // namespace uking::act

namespace uking::ai {

// Enemies

/// Stores a link to an enemy in the player that has targeted it.
void notifyLinkedPlayerOfEnemyDownMaybe(ksys::act::Actor* actor);
bool doesEnemyDreadTargetWeaponMaybe(ksys::act::Actor* actor);
bool doesEnemyTargetHaveDreadedWeaponMaybe(ksys::act::Actor* actor);
/// @param mtx Optional. The matrix of the target is used by default.
/// @param attention_pos Optional. The previous position of the target is used by default.
void setEnemyTarget(ksys::act::Actor* actor, const ksys::act::BaseProcLink& target,
                    const sead::Matrix34f* mtx, const sead::Vector3f* attention_pos);
void resetEnemyTarget(ksys::act::Actor* actor);
bool hasEnemyTarget(ksys::act::Actor* actor);
bool isEnemyTargetPlayer(ksys::act::Actor* actor);
/// Returns null if the actor is not an enemy.
ksys::act::BaseProcLink* getEnemyTargetLink(ksys::act::Actor* actor);
/// Returns a dummy link if the actor is not an enemy.
ksys::act::BaseProcLink& getEnemyTargetLinkOrEmpty(ksys::act::Actor* actor);
bool isEnemyTargetRiding(ksys::act::Actor* actor);
/// @param depth The minimum depth of the water
bool isEnemyTargetSwimming(ksys::act::Actor* actor, f32 depth);
const sead::Vector3f& getEnemyTargetPos(ksys::act::Actor* actor);
const sead::Vector3f& getEnemyTargetField454(ksys::act::Actor* actor);
const sead::Vector3f& getEnemyTargetVelocity(ksys::act::Actor* actor);
const sead::Vector3f& getEnemyTargetAttentionPos(ksys::act::Actor* actor);
const sead::Matrix34f& getEnemyTargetMtx(ksys::act::Actor* actor);
s32 getEnemyTargetStateMaybe(ksys::act::Actor* actor);
bool enemyHasTargetNotInState2To4(ksys::act::Actor* actor);
/// Uses the direction of the camera if the target is the player.
void calcEnemyTargetFacingDirXZMaybe(sead::Vector3f* dir, ksys::act::Actor* actor);
const sead::Vector3f& getEnemyNoticePos(ksys::act::Actor* actor);
/// Checks whether an actor only glows at night and whether it is dark enough.
// 0x00000071005da304
bool isNightGlowActive(ksys::act::BaseProcLink* link);
void setEnemyFlagD68(ksys::act::Actor* actor, u8 flag, bool on);
/// Calculates a position between the target and an anchor that is linked to the actor.
/// @param distance Distance between the anchor and the position
void calcAnchorOffsetTargetPos(sead::Vector3f* pos, ksys::act::Actor* actor,
                               const sead::SafeString& anchor_name, f32 distance);
/// Returns null if the actor is neither an enemy nor an NPC.
act::NoticedActorLinks* getEnemyOrNpcNoticedActorLinks(ksys::act::Actor* actor);
/// Same as getEnemyOrNpcNoticedActorLinks.
// 0x00000071005d9e64
act::NoticedActorLinks* getEnemyOrNpcNoticedActorLinks2(ksys::act::Actor* actor);
/// Finds explosives that are close to an actor or that move towards it.
/// @param distance Maximum distance
/// @param speed The actor escapes from explosives that move faster than this
/// @param angle Maximum angle between the velocity of the explosives and the direction to the actor
// 0x00000071005de7f4
ksys::act::BaseProcLink* findNearbyExplosives(ksys::act::Actor* actor, bool a2, f32 distance,
                                              f32 speed, f32 angle);
// 0x00000071005dec08
bool isCatchTargetUncatchable(ksys::act::BaseProcLink* target, ksys::act::Actor* actor, f32 a3,
                              f32 a4, f32 angle);
bool hasEnemyPendingDamageHitMaybe(ksys::act::Actor* actor);
/// Tells the player that an attack can be dodged with good timing.
void notifyPlayerJustAvoidOnAttackAS(ksys::act::Actor* actor, f32 side_dist, f32 back_dist,
                                     f32 angle, s32 slot);

/// Sends a message to every actor that is linked to the map object of an actor and has a tag.
// 0x00000071005e1884
bool sendMessageToLinkedActorsByTag(ksys::act::Actor* actor, act::MessageSender* sender,
                                    const char* tag);
// 0x00000071005e19f8
bool sendMessageToLinkedActorsByTagOnProcessingThread(ksys::act::Actor* actor,
                                                      act::MessageSender* sender, const char* tag);

// NPCs

void setNpcThreatReactionEnabledMaybe(ksys::act::Actor* actor, bool enabled);
bool isNpcThreatReactionEnabledMaybe(ksys::act::Actor* actor);
void setNpcFlagBit400(ksys::act::Actor* actor, bool on);
void setNpcFlagBit2000(ksys::act::Actor* actor, bool on);
bool isLinkedNpcFlagBit2000Set(ksys::act::BaseProcLink* link);
// FIXME: type
void* getNpcTravelerRouteMover(ksys::act::Actor* actor);

// Weapons. If the actor is not a CombatActor or an NPC, these do nothing.

s32 getWeaponSlotCount(ksys::act::Actor* actor);
void requestEquippedWeaponAction(ksys::act::Actor* actor, s32 weapon_idx,
                                 const act::WeaponActionRequest& request);
void setEquippedWeaponAttackRequest(ksys::act::Actor* actor, s32 weapon_idx,
                                    const act::WeaponAttackRequest& request);
/// @param dir Name of the attack direction (e.g. from an animation event). Only the part before
///            the first comma is used.
/// @param a6 Optional
void attackWithDirTypeString(ksys::act::Actor* actor, s32 weapon_idx, s32 attack_flags, f32 a3,
                             const sead::SafeString* dir, f32 a5, const sead::BitFlag8* a6, s32 a7,
                             s32 a8, s32 a9, s32 a10);
void attackWithDirTypeStringNoCol(ksys::act::Actor* actor, s32 weapon_idx, s32 attack_flags, f32 a3,
                                  const sead::SafeString* dir, f32 a5, const sead::BitFlag8* a6,
                                  s32 a7, s32 a8, s32 a9, s32 a10);
void startWeaponAttackWithDirMaybe(ksys::act::Actor* actor, s32 weapon_idx, s32 attack_flags,
                                   f32 a3, const sead::SafeString* dir, f32 a5,
                                   const sead::BitFlag8* a6, s32 a7);
void requestEquippedWeaponShootArrow(ksys::act::Actor* actor, s32 weapon_idx,
                                     const sead::Vector3f& pos, s32 a4, f32 a5,
                                     const sead::Vector3f* a6,
                                     const ksys::act::BaseProcLink* target);
void requestEquippedWeaponShootAtPos(ksys::act::Actor* actor, s32 weapon_idx,
                                     const sead::Vector3f& pos, s32 a4, f32 a5,
                                     const sead::Vector3f* a6,
                                     const ksys::act::BaseProcLink* target);
bool isEquippedWeaponPreparedMaybe(ksys::act::Actor* actor, s32 weapon_idx);
bool isEquippedWeaponFlag40Maybe(ksys::act::Actor* actor, s32 weapon_idx);
act::Weapon* getEquippedWeaponByIdx(ksys::act::Actor* actor, s32 weapon_idx);
bool isEquippedWeaponArrowNocked(ksys::act::Actor* actor, s32 weapon_idx);
bool combatActorDropWeapon(ksys::act::Actor* actor, const sead::Vector3f& velocity, s32 weapon_idx,
                           bool a4, bool a5, ksys::act::WeaponDropOption* option, bool a7);
bool dropAllWeapons(ksys::act::Actor* actor, const sead::Vector3f& velocity, bool a3, bool a4,
                    ksys::act::WeaponDropOption* option, bool a6);
bool dropAllWeaponsIfCombatActor(ksys::act::Actor* actor, const sead::Vector3f& velocity,
                                 const sead::Vector3f& a3, bool a4, bool a5,
                                 ksys::act::WeaponDropOption* option, bool a7);
bool combatActorDropWatchmanEquipWeapons(ksys::act::Actor* actor, const sead::Vector3f& velocity);
bool combatActorHasWatchmanEquipWeapon(ksys::act::Actor* actor);
bool equipWeaponActor(ksys::act::Actor* actor, ksys::act::WeaponBase* weapon, s32 weapon_idx);
bool isUnarmed(ksys::act::Actor* actor);
void setEquippedWeaponStateRequest(ksys::act::Actor* actor, s32 weapon_idx, const s32& state);
/// Same as getEquippedWeaponByIdx, but returns null if the index is invalid or if the weapon is not
/// in the calc state.
act::Weapon* getEquippedWeaponChecked(ksys::act::Actor* actor, s32 weapon_idx);
bool isEquippedWeaponIgnitable(ksys::act::Actor* actor, s32 weapon_idx);
bool isEquippedWeaponElectrifiable(ksys::act::Actor* actor, s32 weapon_idx);
bool isEquippedWeaponBurning(ksys::act::Actor* actor, s32 weapon_idx);
f32 getEquippedWeaponVoltage(ksys::act::Actor* actor, s32 weapon_idx);
bool isEquippedWeaponMagicFire(ksys::act::Actor* actor, s32 weapon_idx);
bool isEquippedWeaponOnFire(ksys::act::Actor* actor, s32 weapon_idx);
bool isEquippedWeaponVoltagePositive(ksys::act::Actor* actor, s32 weapon_idx);
bool isEquippedWeaponArrowNockedState1Maybe(ksys::act::Actor* actor, s32 weapon_idx);
bool equippedWeaponHasAttackInfo(ksys::act::Actor* actor, s32 weapon_idx);
void drawWeapon(ksys::act::Actor* actor, s32 weapon_idx);
void requestHoldWeapon(ksys::act::Actor* actor, s32 weapon_idx);
bool isWeaponHolstered(ksys::act::Actor* actor, s32 weapon_idx);
bool isEquippedWeaponDrawn(ksys::act::Actor* actor, s32 weapon_idx);
/// Returns -1 if the actor doesn't have a shield.
s32 findShieldSlotIndex(ksys::act::Actor* actor);
/// Returns -1 if there is no such weapon.
s32 getEquippedWeaponTypeBySlot(ksys::act::Actor* actor, s32 weapon_idx);

void deleteActorAndDropForGetMaybe(ksys::act::Actor* actor);
void callDeleteAndCreateDropAndEmit(ksys::act::Actor* actor, s32 emit_type);

/// @param is_shock Whether to set flag 1 of the noise source
void emitNoise(ksys::act::Actor* actor, f32 level, s32 type, bool is_shock);

/// @return false if the actor cannot be damaged.
bool addDamageCallback(ksys::act::Actor* actor, s32 event_id, ksys::act::DamageCallback* callback);
bool removeDamageCallback(ksys::act::Actor* actor, ksys::act::DamageCallback* callback);

bool isWeatherRaining();
/// Checks whether a target of a bee is a player or an actor with a certain tag.
bool isBeeTarget(ksys::act::BaseProcLink* link);
bool isPlayerFartherThan100(ksys::act::Actor* actor);
bool willHitGroundThisFrame(ksys::act::Actor* actor);
bool isEnemyForceTiredLOD(ksys::act::Actor* actor);
/// Adds the position of the player, or a null vector if the player does not exist.
/// @return whether the player exists.
bool addPlayerPosToParamPack(ksys::act::ai::InlineParamPack* params, const char* name);
/// @param link [out] Optional
bool sendMessageToRegistedBroadCastTag(ksys::act::Actor* actor, act::MessageSender* sender,
                                       ksys::act::BaseProcLink* link);
/// Calculates a horizontal vector that is perpendicular to `front`.
void calcHorizontalSideDir(sead::Vector3f* dir, ksys::act::Actor* actor,
                           const sead::Vector3f& front);
void setRagdollConstraintsEnabled(ksys::act::Actor* actor, bool enabled);
void switchToTreeTrunkModel(ksys::act::Actor* actor, s32 a2, s32 a3);
void switchToTreeTrunkModelDefault(ksys::act::Actor* actor);

bool calcFixedAngleLaunchVelocity(sead::Vector3f* velocity, const sead::Vector3f& target,
                                  const sead::Vector3f& gravity, f32 a4, f32 a5);
bool calcFixedAngleShootVelocity(sead::Vector3f* velocity, ksys::act::Actor* actor,
                                 const sead::Vector3f& target, f32 a4, f32 a5);
bool calcProjectileLaunchVelocityWithGravity(sead::Vector3f* velocity, ksys::act::Actor* actor,
                                             const sead::Vector3f& target, f32 speed);
void calcJumpVelocityToPos(sead::Vector3f* velocity, ksys::act::Actor* actor,
                           const sead::Vector3f& pos, f32* time, f32 height, f32 gravity);
void turnCharacterControllerTowardDir(ksys::phys::CharacterController* controller,
                                      ksys::act::Actor* actor, const sead::Vector3f& dir,
                                      f32 ratio);
/// Returns null if the actor is not riding anything.
ksys::act::Actor* getRideHorseActor(ksys::act::Actor* actor);
bool hasPlacementRails(ksys::act::Actor* actor);
bool isPosInNonAutoPlacementArea(const sead::Vector3f& pos);
bool isActorInNonAutoPlacementArea(ksys::act::Actor* actor);
bool isLinkedActorInNonAutoPlacementArea(ksys::act::BaseProcLink* link);

// Bone control. These do nothing if the actor doesn't have a bone controller.

void setBoneControlLookAtPos(ksys::act::Actor* actor, const sead::Vector3f& pos);
void setBoneControlLookAtPosWithOffset(ksys::act::Actor* actor, const sead::Vector3f& pos);
void setBoneControlLookAtPosFlag10Maybe(ksys::act::Actor* actor, const sead::Vector3f& pos);
void setBoneControlLookAtPosWithFlags(ksys::act::Actor* actor, const sead::Vector3f& pos, bool a3,
                                      bool a4);
void setBoneControlNeckOnlyLookAtPosMaybe(ksys::act::Actor* actor, const sead::Vector3f& pos);
void setBoneControlNeckOnlyLookAtPosWithOffsetMaybe(ksys::act::Actor* actor,
                                                    const sead::Vector3f& pos);
/// Makes an enemy look at its target.
void setBoneControlLookAtEnemyTarget(ksys::act::Actor* actor);
void updateBoneControlLookAtPos(ksys::act::Actor* actor, const sead::Vector3f& pos);
void clearBoneControlLookAt(ksys::act::Actor* actor);
void clearBoneControlLookAtPosWithFlags(ksys::act::Actor* actor);
void clearBoneControlLookAtPosFlag10Maybe(ksys::act::Actor* actor);
void clearBoneControlNeckOnlyLookAtMaybe(ksys::act::Actor* actor);
void setBoneControlLookAnglesMaybe(ksys::act::Actor* actor, f32 lr, f32 ud);
void clearBoneControlLookAnglesMaybe(ksys::act::Actor* actor);
void pauseActorBoneControlMaybe(ksys::act::Actor* actor);
void resumeActorBoneControl(ksys::act::Actor* actor);
ksys::act::BoneControlSpine* getActorBoneControlSpine(ksys::act::Actor* actor);
/// Moves a position up by the height of the neck.
void addBoneControlBoneHeightToPos(sead::Vector3f* pos, ksys::act::Actor* actor);
/// Gets the position of the neck.
void getActorBonePos(sead::Vector3f* pos, ksys::act::Actor* actor);
f32 getBoneControlTotalAngleLR(ksys::act::Actor* actor);
f32 getBoneControlTotalAngleUD(ksys::act::Actor* actor);
void setBoneControlOffsetAngleLR(ksys::act::Actor* actor, f32 angle, bool keep_total_angle);
void setBoneControlOffsetAngleUD(ksys::act::Actor* actor, f32 angle, bool keep_total_angle);
void setBoneControlNeckPosOffset(ksys::act::Actor* actor, const sead::Vector3f& offset);

// Actors that are thrown or carried by other actors

/// Gets the direction in which an actor was hit, or its backward direction if there is none.
void getDamageImpactDir(sead::Vector3f* dir, ksys::act::Actor* actor,
                        act::DamageManagerBase* damage_mgr);
/// Like getDamageImpactDir, but uses the direction from the attacker.
void getDamageImpactDirOrBackwardMaybe(sead::Vector3f* dir, ksys::act::Actor* actor,
                                       act::DamageManagerBase* damage_mgr);
/// Calculates the vertical speed (per frame) of an actor that floats in water.
/// @param depth The current depth of the actor
void calcFloatVerticalSpeed(f32* new_speed, f32 speed, f32 depth, f32 float_depth,
                            f32 in_water_depth, f32 a6, f32 a7, f32 a8);
/// @param rate 0 to disable the effect
void applyMimicMaterialToModelAndWeapons(ksys::act::Actor* actor, s32 material, f32 rate);

/// Marks an actor as thrown. This is used to damage other actors.
void startThrownPhysics(ksys::act::Actor* actor, s32 a2, u8 a3, bool a4, bool a5, bool a6, bool a7);
void stopThrownPhysics(ksys::act::Actor* actor);
void setCharacterControllerThrownTagMaybe(ksys::phys::CharacterController* controller, s32 a2,
                                          u8 a3, bool a4, bool a5, bool a6, bool a7);
void setRigidBodyThrownTagMaybe(ksys::phys::RigidBody* body, s32 a2, u8 a3, bool a4, bool a5,
                                bool a6, bool a7);
void resetCharacterControllerThrownTagMaybe(ksys::phys::CharacterController* controller);
void attachGrabbedActor(ksys::act::Actor* actor, ksys::act::Actor* grabbed_actor, s32 weapon_idx);
void setCarriedStateThrownScaledVelocityMaybe(ksys::act::Actor* actor,
                                              const sead::Vector3f& velocity);
void setCarriedStateThrownAtTargetMaybe(ksys::act::Actor* actor, const sead::Vector3f& target,
                                        f32 a3, f32 a4);
void setCarriedStateThrownRawVelocityMaybe(ksys::act::Actor* actor, const sead::Vector3f& velocity);
void setCarriedStateThrownWithVelocityMaybe(ksys::act::Actor* actor,
                                            const sead::Vector3f& velocity);
void setCarriedStateDroppedMaybe(ksys::act::Actor* actor);
void setCarriedStatePutMaybe(ksys::act::Actor* actor);
void setCarriedStateThrowMaybe(ksys::act::Actor* actor);
void attachActorHandleToGrabBoneMaybe(ksys::act::Actor* actor, ksys::act::BaseProcHandle* handle,
                                      s32 grab_idx);
void setCarriedStateHeldMaybe(ksys::act::Actor* actor);
bool isCarried(ksys::act::Actor* actor);
bool isCarriedStateThrownMaybe(ksys::act::Actor* actor);
bool isCarriedStateHeldMaybe(ksys::act::Actor* actor);
bool isCarriedStateDroppedMaybe(ksys::act::Actor* actor);
bool isCarriedStatePutMaybe(ksys::act::Actor* actor);
bool isCarriedStateThrowMaybe(ksys::act::Actor* actor);
const sead::Vector3f& getCarriedThrowVelocityMaybe(ksys::act::Actor* actor);
const sead::Matrix34f& getCarriedMtx(ksys::act::Actor* actor);
const sead::SafeString& getCarriedBoneName(ksys::act::Actor* actor);
void resetCarriedStateMaybe(ksys::act::Actor* actor);
void setCarriedLinkActorMaybe(ksys::act::Actor* actor, ksys::act::Actor* carrier);

/// Hides an actor from the player's targeting except for LockOn and AutoAim.
void enableOnlyLockOnAndAutoAimAttClients(ksys::act::Actor* actor);
void setLockOnAttClientFlag1(ksys::act::Actor* actor);
void clearLockOnAttClientFlag1(ksys::act::Actor* actor);
void setChemicalPowerEnabledAndResetVoltage(ksys::act::Actor* actor, bool enabled);

// Animation events. Hold events have a duration; "active" means that the event is currently being
// held. All attack functions check event 3 (Attack).
// info [out] Optional

bool checkASTriggerEvent(ksys::act::Actor* actor, s32 event_id, ksys::as::ASEventInfo* info,
                         s32 slot, s32 seq_bank);
bool checkASHoldEventStart(ksys::act::Actor* actor, s32 event_id, ksys::as::ASEventInfo* info,
                           s32 slot, s32 seq_bank);
bool checkASHoldEventEnd(ksys::act::Actor* actor, s32 event_id, ksys::as::ASEventInfo* info,
                         s32 slot, s32 seq_bank);
bool checkASHoldEventActive(ksys::act::Actor* actor, s32 event_id, ksys::as::ASEventInfo* info,
                            s32 slot, s32 seq_bank);
bool checkASAttackEventStart(ksys::act::Actor* actor, ksys::as::ASEventInfo* info, s32 slot,
                             s32 seq_bank);
bool checkASAttackEventEnd(ksys::act::Actor* actor, ksys::as::ASEventInfo* info, s32 slot,
                           s32 seq_bank);
bool checkASAttackEventActive(ksys::act::Actor* actor, ksys::as::ASEventInfo* info, s32 slot,
                              s32 seq_bank);
/// Also checks event 0x10.
bool checkASAttackEventActiveAny(ksys::act::Actor* actor, ksys::as::ASEventInfo* info, s32 slot,
                                 s32 seq_bank, bool check_speed);

/// Splits a string at commas.
/// @return false if the string is empty.
bool getFirstCommaToken(sead::BufferedSafeString* token, const sead::SafeString& string);
/// @return false if the string has less than two parts.
bool getSecondCommaToken(sead::BufferedSafeString* token, const sead::SafeString& string);

/// Returns null if the actor is not an enemy.
act::NavSearchControl* getEnemyNavSearchControl(ksys::act::Actor* actor);
/// The control is only created for enemies that have requested it.
void requestEnemyNavSearchControl(ksys::act::Actor* actor);

/// Handles the messages that are sent when the player takes an item.
/// @param item  The actor is used if this is null.
bool handleGetItemMessage(const ksys::Message* message, act::RearmingAttentionBinder* binder,
                          ksys::act::Actor* actor, ksys::act::Actor* item);

}  // namespace uking::ai
