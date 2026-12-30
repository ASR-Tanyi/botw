#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actCCAccessor.h"
#include "KingSystem/Physics/System/physRayCast.h"

namespace ksys::act {
class BaseProcHandle;
class Chemical;
class Actor;
class ActorLinkConstDataAccess;
class BaseProcLink;
class DamageCause;
}  // namespace ksys::act

namespace ksys::as {
class ASList;
}

namespace ksys::map {
class Object;
}

namespace ksys::phys {
class CharacterController;
class RayCastForRequest;
class RigidBody;
}

namespace uking::act {

class DamageManagerBase;
class NoticedActorLinks;
class PlayerBase;
class Rideable;
class Weapon;
struct SensorAttackInfo;
enum class WeaponType;

// 0x00000071007a4a90
bool isActorOnGroundContact(ksys::act::Actor* actor, bool x);

bool isPlayerDead();
bool isPlayerDamageOrDeathActionActiveMaybe();
bool isSlowTimeMaybe();
/// Time scale that is used while time is slowed down.
extern const f32 cSlowTimeRate;
bool isPlayerSlowTimeActive();
const sead::Vector3f& getPlayerPosition();
const sead::Matrix34f& getPlayerMtx();
/// Returns the player link, or a dummy link if PlayerInfo has not been created yet.
ksys::act::BaseProcLink& getPlayerLink();
ksys::act::Actor* getPlayerActorOrNull();

bool isActorDeadOrDying(ksys::act::Actor* actor);
bool isInWaterIce(ksys::act::Actor* actor);
bool isInWaterHot(ksys::act::Actor* actor);
// 0x0000007100732fc0
void calcDamage(ksys::act::Actor* actor);
// 0x000000710079dfc0
bool actorHasTgtBody(ksys::act::Actor* actor);
// 0x00000071006d28ac
bool hasAtkOrDamageParamMaybe(ksys::act::Actor* actor);
// 0x00000071006d28fc
DamageManagerBase* makeDamageMgr(ksys::act::Actor* actor, sead::Heap* heap);
// 0x00000071007393ec
void addBodyAndCharacterControllerToWorld(ksys::act::Actor* actor);
DamageManagerBase* getDamageManager(ksys::act::Actor* actor);

/// @return 0 if there is no grass (or no terrain) at the specified position.
s32 getGrassHeightAtPos(f32* height, const sead::Vector3f& pos);
/// @return 0 if there is no terrain at the specified position.
s32 getTerrainHeight(f32* height, const sead::Vector3f& pos);
/// Same as getGrassHeightAtPos, but the height is 0 if the position is too far above the grass.
s32 getGrassHeightIfPosInGrass(f32* height, const sead::Vector3f& pos);
/// @param max_distance Maximum vertical distance between the position and the ground.
bool getTerrainMaterialNearPos(s32* material, const sead::Vector3f& pos, f32 max_distance);
/// @return 0 if there is no water at the specified position.
s32 getWaterHeight(f32* height, const sead::Vector3f& pos);

/// Copies a matrix with the scale removed from its rotation part.
void removeMtx34Scale(sead::Matrix34f* out, const sead::Matrix34f& mtx);

/// Simulates a jump frame by frame.
/// @param speed [out] Horizontal speed that is required to reach the target
/// @param frame_count [out] Number of frames until the target height is reached
/// @param jump_speed Initial vertical speed
/// @return false if the jump is not high enough to reach the target.
bool calcJumpFrameCountAndHorizontalSpeed(f32* speed, f32* frame_count, const sead::Vector3f& pos,
                                          const sead::Vector3f& target,
                                          const sead::Vector3f& gravity, f32 jump_speed);
/// Calculates how to jump to a target.
/// @param speed [out] Horizontal speed
/// @param time [out] Duration of the jump
/// @param height Jump height
/// @return false if the target cannot be reached.
bool calcJumpSpeedAndTimeForHeight(f32* speed, f32* time, const sead::Vector3f& pos,
                                   const sead::Vector3f& target, const sead::Vector3f& gravity,
                                   f32 height);
/// Returns the initial speed that is required to jump to the specified height.
f32 calcJumpSpeedForHeight(const sead::Vector3f& gravity, f32 height);
/// Returns how long it takes to jump to the specified height and to fall back down.
f32 calcJumpDurationForHeight(const sead::Vector3f& gravity, f32 height);

/// Calculates the pitch angles at which a projectile must be launched to hit a target.
/// @param angle1 [out] First solution
/// @param angle2 [out] Second solution (optional)
/// @return false if the target cannot be reached. The angles are still set to a reasonable value.
bool calcProjectileLaunchAngles(f32* angle1, const sead::Vector3f& pos,
                                const sead::Vector3f& target, f32 speed, f32 gravity,
                                f32* angle2 = nullptr);
/// @return false if the target cannot be reached.
bool calcProjectileLaunchVelocity(sead::Vector3f* velocity, const sead::Vector3f& pos,
                                  const sead::Vector3f& target, f32 speed, f32 gravity);

/// These return an empty string if the slot index is invalid.
const sead::SafeString& getGiantArmorSlotRigidBodyName(ksys::act::Actor* actor, s32 slot);
const sead::SafeString& getGiantArmorSlotNodeName(ksys::act::Actor* actor, s32 slot);
const sead::SafeString& getGiantArmorSlotDefaultActorName(ksys::act::Actor* actor, s32 slot);
const sead::SafeString& getNpcEquipName(ksys::act::Actor* actor, s32 slot);

f32 getEnemyRaceWeaponScaleByType(ksys::act::Actor* actor, const WeaponType& type);

// 0x000000710073bb88
bool actorHasTagCanGetPouch(const sead::SafeString& name);
// 0x000000710073b7b4
bool triggerGetAnotherItemDemo(ksys::act::Actor* actor, const sead::SafeString& item_name,
                               bool can_get_pouch, bool a4, void* a5);

/// Returns an empty string if the actor is not a weapon.
// 0x0000007100674804
s32 get10();
// 0x0000007100732fc0
void calcDamage(ksys::act::Actor* actor);
// 0x000000710073bd34
void masterSwordBroken();
// 0x00000071006e3b64
void copyActorAtkField20FromActor(ksys::act::ActorLinkConstDataAccess* accessor,
                                  ksys::act::Actor* actor);
// 0x0000007100674774
s8 sub_7100674774();
// 0x000000710067477c
bool sub_710067477C();
// 0x00000071002eed40
bool launchPreparedBullet(ksys::act::BaseProcHandle* handle, Weapon* weapon,
                          const sead::Matrix34f& mtx, ksys::act::Actor* owner);
// 0x00000071006f5934
bool isChemicalFlag2Set(ksys::act::Chemical* chemical);
// 0x00000071006f5a80
void addChemicalToWorld(ksys::act::Chemical* chemical);
void markChemicalForRemoval(ksys::act::Chemical* chemical);
// 0x0000007100da0b00
void emitItemKirakira(bool x, sead::Vector3f pos);
// 0x000000710073bce4
void weaponBroken(ksys::act::Actor* weapon);
// 0x000000710073bef0
void dropActorFromPorchCalculateMtx(sead::Matrix34f* mtx, ksys::act::Actor* actor);
const sead::SafeString& getWeaponSubType(ksys::act::Actor* actor);
const sead::SafeString& getWeaponSubType(ksys::act::BaseProcLink* link);
const sead::SafeString& getWeaponSubType(const ksys::act::ActorLinkConstDataAccess& accessor);
/// Returns how close a target must be to dodge an attack with good timing.
f32 getWeaponJustAvoidAcceptRange(ksys::act::Actor* actor, s32 weapon_idx);

void getActorGravity(sead::Vector3f* gravity, ksys::act::Actor* actor);
inline sead::Vector3f getActorGravity(ksys::act::Actor* actor) {
    sead::Vector3f gravity;
    getActorGravity(&gravity, actor);
    return gravity;
}
void getActorGravityPerFrame(sead::Vector3f* gravity, ksys::act::Actor* actor);
f32 getActorGravityFactor(ksys::act::Actor* actor);
void setActorGravityFactor(ksys::act::Actor* actor, f32 factor);

/// Checks whether the horizontal direction from `from` to `to` is within `angle` of `dir`.
bool isHorizontalDirWithinAngle(const sead::Vector3f& to, const sead::Vector3f& from,
                                const sead::Vector3f& dir, f32 angle);

/// Checks whether a position is in front of a matrix, ignoring the vertical axis.
bool isPosInMtxFrontConeHorizontal(const sead::Vector3f& pos, const sead::Matrix34f& mtx,
                                   f32 angle);

/// Checks whether a position is in a view cone (ignoring the vertical axis for the angle) and that
/// nothing is in the way.
/// @param min_distance The angle is not checked if the position is closer than this.
/// @param y_offset Vertical offset for the line of sight check
bool isPosInConeAndUnobstructed(const sead::Vector3f& pos, const sead::Vector3f& eye_pos,
                                const sead::Vector3f& dir, f32 max_distance, f32 min_height,
                                f32 max_height, f32 angle, f32 min_distance, f32 y_offset);
/// @param mtx The matrix of the eye.
inline bool isPosInConeAndUnobstructed(const sead::Vector3f& pos, const sead::Matrix34f& mtx,
                                       f32 max_distance, f32 min_height, f32 max_height, f32 angle,
                                       f32 min_distance, f32 y_offset) {
    sead::Vector3f eye_pos;
    mtx.getTranslation(eye_pos);
    const sead::Vector3f dir = mtx.getBase(2);
    return isPosInConeAndUnobstructed(pos, eye_pos, dir, max_distance, min_height, max_height,
                                      angle, min_distance, y_offset);
}

/// Checks whether the target of an enemy is too far away or behind something. This always returns
/// false if the enemy can see its target.
/// @param min_height Minimum height of the target, relative to the eyes of the enemy
/// @param max_height Maximum height of the target, relative to the eyes of the enemy
bool cannotSeeEnemyTarget(ksys::act::Actor* actor, f32 max_distance, f32 min_height,
                          f32 max_height);

// Ray casts. All output parameters are optional, and y_offset is added to both ends of the ray.
// These return true if something was hit.
bool rayCastGroundAlongDir(sead::Vector3f* hit_pos, const sead::Vector3f& from,
                           const sead::Vector3f& dir, f32 distance);
bool rayCastGroundAndWater(const sead::Vector3f& from, const sead::Vector3f& to, f32 y_offset,
                           sead::Vector3f* hit_pos, sead::Vector3f* hit_normal,
                           ksys::phys::MaterialMask* hit_material);
bool rayCastGroundObjectRope(const sead::Vector3f& from, const sead::Vector3f& to, f32 y_offset,
                             ksys::phys::RayCast::NormalCheckingMode mode, sead::Vector3f* hit_pos,
                             sead::Vector3f* hit_normal, ksys::phys::MaterialMask* hit_material);
/// @param actor If not null, bodies that belong to this actor will be ignored.
bool rayCastGroundObjectRope(const sead::Vector3f& from, const sead::Vector3f& to, f32 y_offset,
                             ksys::phys::RayCast::NormalCheckingMode mode, ksys::act::Actor* actor,
                             sead::Vector3f* hit_pos, sead::Vector3f* hit_normal,
                             ksys::phys::MaterialMask* hit_material);
ksys::phys::SystemGroupHandler* getActorGroupHandler(ksys::act::Actor* actor,
                                                     ksys::phys::ContactLayerType type);
bool rayCastGroundObject(const sead::Vector3f& from, const sead::Vector3f& to, f32 y_offset,
                         ksys::phys::RayCast::NormalCheckingMode mode, sead::Vector3f* hit_pos,
                         sead::Vector3f* hit_normal, ksys::phys::MaterialMask* hit_material);
bool rayCastGround(const sead::Vector3f& from, const sead::Vector3f& to, f32 y_offset,
                   sead::Vector3f* hit_pos, sead::Vector3f* hit_normal,
                   ksys::phys::MaterialMask* hit_material);
bool rayCastGround(const sead::Vector3f& from, const sead::Vector3f& to, f32 y_offset,
                   ksys::phys::RayCast::NormalCheckingMode mode, sead::Vector3f* hit_pos,
                   sead::Vector3f* hit_normal, ksys::phys::MaterialMask* hit_material);
/// @param actor If not null, bodies that belong to this actor will be ignored.
bool rayCastGround(const sead::Vector3f& from, const sead::Vector3f& to, f32 y_offset,
                   ksys::phys::RayCast::NormalCheckingMode mode, ksys::act::Actor* actor,
                   sead::Vector3f* hit_pos, sead::Vector3f* hit_normal,
                   ksys::phys::MaterialMask* hit_material);
/// @return false if the ray cast is already being processed.
bool requestRayCastGround(ksys::phys::RayCastForRequest* ray_cast, const sead::Vector3f& from,
                          const sead::Vector3f& to, ksys::phys::RayCast::NormalCheckingMode mode);

/// @param tolerance Maximum horizontal distance between the start on the nav mesh and `to`.
/// @param start_pos [out] Optional. The start position on the nav mesh.
bool checkNavMeshLineOfSight(const sead::Vector3f& from, const sead::Vector3f& to,
                             sead::Vector3f* start_pos, f32 tolerance, f32 height_tolerance);
/// Checks whether it is possible to move along the nav mesh from a position in a direction.
/// @param from The position of the actor is used if this is NaN.
/// @param start_pos [out] Optional. The start position on the nav mesh.
/// @param hit_pos [out] Optional. The last position that can be reached.
/// @param tolerance Positions that are closer to the end than this distance count as the end.
// 0x000000710072edfc
bool checkNavMeshLineOfSightAlongDir(ksys::act::Actor* actor, const sead::Vector3f& from,
                                     const sead::Vector3f& dir, sead::Vector3f* start_pos,
                                     sead::Vector3f* hit_pos, f32 distance, s32 a10, f32 tolerance,
                                     f32 a8, f32 radius, bool a11);
bool checkNavMeshLineOfSightAlongDir(ksys::act::Actor* actor, const sead::Vector3f& from,
                                     const sead::Vector3f& dir, sead::Vector3f* hit_pos,
                                     f32 distance, f32 tolerance, f32 a7, f32 radius, s32 a9);
bool checkNavMeshLineOfSightAlongDir(ksys::act::Actor* actor, const sead::Vector3f& dir,
                                     sead::Vector3f* hit_pos, f32 distance, f32 tolerance, f32 a6,
                                     f32 radius, s32 a8);
/// @param start_distance The start position is moved by this distance. The radius of the actor is
/// used if this is negative.
bool checkNavMeshLineOfSightAlongDir(ksys::act::Actor* actor, const sead::Vector3f& from,
                                     const sead::Vector3f& dir, sead::Vector3f* hit_pos,
                                     f32 distance, f32 tolerance, f32 a7, f32 start_distance);
// These check the direction from one position to another.
bool checkNavMeshLineOfSightInDir(ksys::act::Actor* actor, const sead::Vector3f& from,
                                  const sead::Vector3f& to, sead::Vector3f* hit_pos, f32 tolerance,
                                  f32 a6, s32 a7);
/// Starts from the position of the actor.
bool checkNavMeshLineOfSightInDir(ksys::act::Actor* actor, const sead::Vector3f& to,
                                  sead::Vector3f* hit_pos, f32 tolerance, f32 a5, s32 a6);
/// @param extra_tolerance Added to the radius of the actor.
bool checkNavMeshLineOfSightInDirForActor(ksys::act::Actor* actor, const sead::Vector3f& from,
                                          const sead::Vector3f& to, sead::Vector3f* hit_pos,
                                          f32 extra_tolerance, f32 a6, s32 a7);
/// Checks whether something on the nav mesh prevents the actor from moving in a direction.
bool isNavMeshPathBlocked(ksys::act::Actor* actor, const sead::Vector3f& dir, f32 distance,
                          sead::Vector3f* start_pos, bool a5, bool* a6);

/// Checks whether there is a direct way along the nav mesh from one position to another.
/// @param from The position of the actor is used if this is NaN.
/// @param radius The radius of the actor is used if this is negative.
/// @param hit_pos [out] Optional. The last position that can be reached.
// 0x000000710072f28c
bool checkNavMeshLineOfSight(ksys::act::Actor* actor, const sead::Vector3f& from,
                             const sead::Vector3f& to, sead::Vector3f* a7, sead::Vector3f* hit_pos,
                             f32 radius, f32 a5, s32 a9, bool a10, f32 a6);
bool checkNavMeshLineOfSight(ksys::act::Actor* actor, const sead::Vector3f& from,
                             const sead::Vector3f& to, sead::Vector3f* hit_pos);
bool checkNavMeshLineOfSight(ksys::act::Actor* actor, const sead::Vector3f& from,
                             const sead::Vector3f& to, sead::Vector3f* hit_pos, f32 radius, s32 a6);
/// Same as checkNavMeshLineOfSight, but with the radius of the actor (or 0 if it has none).
bool checkNavMeshLineOfSightForActor(ksys::act::Actor* actor, const sead::Vector3f& from,
                                     const sead::Vector3f& to, sead::Vector3f* hit_pos, s32 a5);
/// @param extra_radius Added to the radius of the actor.
bool checkNavMeshLineOfSightForActor(ksys::act::Actor* actor, const sead::Vector3f& from,
                                     const sead::Vector3f& to, sead::Vector3f* hit_pos,
                                     f32 extra_radius, s32 a6);
// These start from the position of the actor on the nav mesh.
bool checkNavMeshLineOfSightTo(ksys::act::Actor* actor, const sead::Vector3f& to,
                               sead::Vector3f* hit_pos, s32 a4);
bool checkNavMeshLineOfSightTo(ksys::act::Actor* actor, const sead::Vector3f& to,
                               sead::Vector3f* hit_pos, f32 radius, s32 a5);
// These start from the translation of the actor matrix.
bool checkNavMeshLineOfSightFromActor(ksys::act::Actor* actor, const sead::Vector3f& to,
                                      sead::Vector3f* hit_pos, f32 a3);
bool checkNavMeshLineOfSightFromActor(ksys::act::Actor* actor, const sead::Vector3f& to,
                                      sead::Vector3f* hit_pos, f32 radius, f32 a4);
/// @return 0 if the actor cannot move on the nav mesh.
f32 getNavMeshRadius(ksys::act::Actor* actor);

/// @param max_distance Maximum distance between the position and the nav mesh
bool isPosOnNavMesh(const sead::Vector3f& pos, f32 max_distance);
/// Checks whether an actor is allowed to be at its current position on the nav mesh.
bool isActorOnTraversableNavMesh(ksys::act::Actor* actor);
bool isPosOnTraversableNavMesh(ksys::act::Actor* actor, const sead::Vector3f& pos,
                               f32 max_distance);
bool isPosInConeAndReachable(ksys::act::Actor* actor, const sead::Vector3f& pos,
                             const sead::Matrix34f& mtx, f32 max_distance, f32 min_height,
                             f32 max_height, f32 angle, f32 min_distance, f32 y_offset);

f32 getWeaponAttackRange(ksys::act::Actor* actor, s32 weapon_idx);
/// @param a2 Whether state 3 counts as well.
bool isEnemyFightingMaybe(ksys::act::Actor* actor, bool a2);

// 0x0000007100739e24
bool isEatTarget(ksys::act::Actor* actor, ksys::act::BaseProcLink* link, s32 a3);
// 0x000000710073697c
bool getLinkActorAIBool(ksys::act::BaseProcLink* link, const sead::SafeString& name);
// 0x00000071007369d0
bool getLinkActorBoolParam(ksys::act::BaseProcLink* link, const sead::SafeString& name);
// 0x000000710073d584
bool isActorInEnemyTeamOfLink(ksys::act::Actor* actor, ksys::act::BaseProcLink* link);
/// Checks whether enemies of the same race attack actors with the specified profile.
// 0x0000007100739a10
bool isInEnemyRaceTargetActorType(ksys::act::Actor* actor, const sead::SafeString& profile);
// 0x00000071007399b4
bool isEnemyRaceTargetByTag(ksys::act::Actor* actor,
                            const ksys::act::ActorLinkConstDataAccess& accessor);

/// Ignores the vertical axis.
// 0x0000007100023358
bool isNpcWithFlagBit40000(const ksys::act::ActorLinkConstDataAccess& accessor);

inline f32 getHorizontalDistance(const sead::Vector3f& a, const sead::Vector3f& b) {
    return (sead::Vector2f(a.x, a.z) - sead::Vector2f(b.x, b.z)).length();
}
bool isActorWithinDistance(ksys::act::Actor* actor, ksys::act::Actor* other, f32 distance);
bool isActorWithinDistance(ksys::act::Actor* actor, ksys::act::BaseProcLink* other, f32 distance);
bool isActorWithinDistance(ksys::act::BaseProcLink* link, ksys::act::BaseProcLink* other,
                           f32 distance);

/// See isPosInConeAndUnobstructed. The angle is always checked.
bool isPosInActorFrontConeAndUnobstructed(ksys::act::Actor* actor, const sead::Vector3f& pos,
                                          f32 min_height, f32 max_height, f32 max_distance,
                                          f32 angle, f32 y_offset);
bool isPlayerInActorFrontConeAndUnobstructed(ksys::act::Actor* actor, f32 min_height,
                                             f32 max_height, f32 max_distance, f32 angle,
                                             f32 y_offset);

/// Physics state of an actor before a call to disableActorPhysicsAndTargeting.
struct ActorPhysicsStateMaybe {
    s32 character_motion_type = 1;
    s32 body_motion_type = 0;
    bool _8 = false;
    bool _9 = true;
    bool _a = true;
};

void disableActorPhysicsAndTargeting(ksys::act::Actor* actor, ActorPhysicsStateMaybe* state,
                                     bool keep_life_gauge, bool a4);
void restoreActorPhysicsAndTargeting(ksys::act::Actor* actor, ActorPhysicsStateMaybe* state,
                                     bool keep_life_gauge);

void disableAttClientsAndTgtBodyContact(ksys::act::Actor* actor);
void restoreTgtBodyContactLayer(ksys::act::Actor* actor);
void resetTgtBodyFromParamByName(ksys::act::Actor* actor, const sead::SafeString& name);
void removeAtkBodyFromWorldByName(ksys::act::Actor* actor, const sead::SafeString& name);
void removeAtkRigidBodiesFromWorld(ksys::act::Actor* actor);
void reduceAngularVelocityByRatio(ksys::act::Actor* actor, f32 ratio);
bool isBgGroundHit(ksys::act::Actor* actor, bool x);
bool hasSteepContact(ksys::act::Actor* actor, bool x);

void dampCharacterControllerAngularVelocity(ksys::phys::CharacterController* controller, f32 ratio);
/// @param scale Factor for the velocity of the animation
void applyAnimDrivenMotionToCharacterControllerScaled(ksys::as::ASList* as_list,
                                                      ksys::phys::CharacterController* controller,
                                                      f32 scale);

void dampRigidBodyLinearVelocity(ksys::phys::RigidBody* body, f32 ratio);
void dampRigidBodyAngularVelocity(ksys::phys::RigidBody* body, f32 ratio);

void setWarpEffectValueWithLinkedEnemies(ksys::act::Actor* actor, f32 value, bool x);

void setActorMaxFallSpeed60(ksys::act::Actor* actor);
/// Always returns 0.
s32 getPlayerSwordSlotIndex(ksys::act::Actor* actor);
/// Always returns 1.
s32 getPlayerShieldSlotIndex(ksys::act::Actor* actor);

void setTgIgnoreObstacle(ksys::act::Actor* actor, bool ignore);

/// Returns a comma separated list of the tags of items that can be obtained.
const char* getCanGetItemTags();
/// @param is_ex Whether to upgrade the extra stamina
void startStaminaGaugeUpDemo(bool is_stamina_up, bool is_ex);

const s32& getItemBuyingPrice(const ksys::act::ActorLinkConstDataAccess& accessor);
bool setIsPlayerPut(ksys::act::Actor* actor, bool is_player_put);

// Game data flags for enemies. Most of these are per map object, so they do nothing (or return
// false) for actors that were not placed on the map.

/// Sets the defeat flag of a Talus, Hinox or Molduga and updates the number of defeated enemies.
void onBigEnemyDefeated(ksys::act::Actor* actor);
bool isDefeated(ksys::act::Actor* actor);
/// Checks whether Kilton's shop has been activated for this kind of enemy.
bool isMonsterShopActivated(ksys::act::Actor* actor);
void incrementDefeatedCount(ksys::act::Actor* actor);
void setNecklaceFlag(ksys::act::Actor* actor, s32 idx);
bool checkNecklaceFlag(ksys::act::Actor* actor, s32 idx);
void setOreDropFlag(ksys::act::Actor* actor, s32 idx);
bool checkOreDropFlag(ksys::act::Actor* actor, s32 idx);
void setWeaponDropFlag(ksys::act::Actor* actor);
bool checkWeaponDropFlag(ksys::act::Actor* actor);
bool checkWeaponDropFlag(const ksys::map::Object* object);
void setPartsDropFlag(ksys::act::Actor* actor, s32 idx);
bool checkPartsDropFlag(ksys::act::Actor* actor, s32 idx);

bool isHitImpactForceDamageTypeMaybe(s32 damage_type);
// 0x0000007100732664
void applyShieldOrSelfChemicalToActor(ksys::act::Actor* actor, ksys::act::BaseProcLink* source,
                                      ksys::phys::RigidBody* body, u8 element, s32 idx);
// 0x000000710073278c
void applyOwnChemicalToActor(ksys::act::Actor* actor, ksys::act::BaseProcLink* source,
                             ksys::phys::RigidBody* body, u8 element, s32 idx);
bool isGuardDamageType11To13Maybe(s32 damage_type);
bool isGuardDamageType9_10_14Maybe(s32 damage_type);

bool isMasterSword(ksys::act::BaseProcLink* link);

// 0x00000071006d7038
// 0x00000071006d8de8
/// @return how much farther an actor is blown away because of the weapon of the attacker.
f32 getAttackerWeaponImpactScale(DamageManagerBase* damage_mgr);
bool isSilentKillAttack(ksys::act::Actor* actor, SensorAttackInfo* info);
// 0x00000071007324e0
void getEquippedShieldOrSelfAccess(ksys::act::ActorLinkConstDataAccess* accessor,
                                   ksys::act::Actor* actor);
// 0x0000007100734e68
void getEquippedShieldAccess(ksys::act::ActorLinkConstDataAccess* accessor,
                             ksys::act::Actor* actor);

/// Checks whether an actor can currently be killed with a sneakstrike.
bool isSilentKillable(ksys::act::Actor* attacker,
                      const ksys::act::ActorLinkConstDataAccess& target);
bool isSilentKillable(const ksys::act::ActorLinkConstDataAccess& attacker,
                      ksys::act::Actor* target);
bool isSilentKillable(ksys::act::BaseProcLink* attacker, ksys::act::Actor* target);
// 0x0000007100735d2c
bool canSilentKillFromLink(ksys::act::BaseProcLink* attacker, ksys::act::Actor* target);

/// Returns 0 if the actor is not an enemy.
s32 getEnemyPower(ksys::act::Actor* actor);

bool isExplosivesEnemyAI(ksys::act::BaseProcLink* link);
bool isExplosive(ksys::act::BaseProcLink* link);

/// Checks whether the player is currently limited to the One-Hit Obliterator.
bool isPlayingOneHitObliteratorQuest();
/// @param check_active Whether to also check that the weapon can be used right now
bool isOneHitObliterator(ksys::act::Actor* actor, bool check_active);
bool isOneHitObliterator(ksys::act::BaseProcLink* link, bool check_active);
bool isOneHitObliterator(const ksys::act::ActorLinkConstDataAccess& accessor, bool check_active);
bool isOneHitObliteratorActorName(const sead::SafeString& name);
bool isOneHitObliteratorActive(const ksys::act::ActorLinkConstDataAccess& accessor);

bool hasAttackInfo(ksys::act::Actor* actor);

/// Checks whether both actors are wolves or both are bears.
bool isSameAnimalTypeWolfOrBear(ksys::act::Actor* actor, ksys::act::BaseProcLink* other);
bool isKokko(ksys::act::BaseProcLink* link);

sead::Vector3f getPreviousPos(ksys::act::BaseProcLink* link);

bool isLargeHitImpactDamageTypeMaybe(s32 damage_type);
bool isBlownOffDamageTypeMaybe(s32 damage_type);
bool isDamageType6To8(s32 damage_type);
bool isFallDamageTypeMaybe(s32 damage_type);

bool getAttackTypeName(const sead::BitFlag32& attack_type, sead::SafeString* name);
bool getAttackTypeName(const SensorAttackInfo* info, sead::SafeString* name);
bool isDamageManagerField54_1_2_5(ksys::act::Actor* actor);
bool getImpactSizeName(const sead::BitFlag32& impact_flags, sead::SafeString* name);
bool getImpactSizeName(const SensorAttackInfo* info, sead::SafeString* name);
ksys::act::DamageCause getDamageCause(ksys::act::Actor* actor);

/// @return false if the actor doesn't have any damage parameters.
bool getDamageReactionFromDamageParam(f32* rate, s32* reaction, ksys::act::Actor* actor,
                                      const sead::SafeString& attack_type,
                                      const sead::SafeString& impact_size);
void calcAttackDamageFromImpactMaybe(s32* damage, s32* f48, s32* reaction, ksys::act::Actor* actor,
                                     SensorAttackInfo* info);
// 0x0000007100737000
bool isAttackSpHitTarget(ksys::act::Actor* actor, ksys::act::BaseProcLink* attacker,
                         bool is_weak_point);
// 0x0000007100734228
void applyAttackImpulseFromAttackInfo0(ksys::act::Actor* actor);
f32 getAttackSpHitDamageRatio(ksys::act::Actor* actor, ksys::act::BaseProcLink* attacker);
s32 getAttackSpHitDamage(ksys::act::Actor* actor);

// See the ksys::act versions of these functions.
void setLinearVelocityPerFrame(ksys::phys::CharacterController* controller,
                               const sead::Vector3f& velocity);
void setAngularVelocityPerFrame(ksys::phys::CharacterController* controller,
                                const sead::Vector3f& velocity);
void setLinearVelocityPerFrame(ksys::phys::RigidBody* body, const sead::Vector3f& velocity);
void setAngularVelocityPerFrame(ksys::phys::RigidBody* body, const sead::Vector3f& velocity);

/// These get the rotation of the character controller or the main body if possible.
void initActorRotationMatrix(sead::Matrix33f* mtx, ksys::act::Actor* actor);
void getActorRotationMatrix(sead::Matrix33f* mtx, ksys::act::Actor* actor);
void setCharacterControllerRotationMatrix(const sead::Matrix33f& mtx,
                                          ksys::phys::CharacterController* controller);
void rotateMatrixTowardsDir(sead::Matrix33f* mtx, const sead::Vector3f& dir,
                            const sead::Vector3f& up, f32 ratio, f32 max, f32 min, bool x);
// These are identical to the functions above.
void initActorRotationMatrix2(sead::Matrix33f* mtx, ksys::act::Actor* actor);
void getActorRotationMatrix2(sead::Matrix33f* mtx, ksys::act::Actor* actor);
void setCharacterControllerRotationMatrix2(const sead::Matrix33f& mtx,
                                           ksys::phys::CharacterController* controller);
void rotateMatrixTowardsDir2(sead::Matrix33f* mtx, const sead::Vector3f& dir,
                             const sead::Vector3f& up, f32 ratio, f32 max, f32 min, bool x);

void rotateMtx33TowardsMtx34Eased2(sead::Matrix33f* mtx, const sead::Matrix34f& target, f32 ratio,
                                   f32 max, f32 min);

void setCharacterControllerFrontDir(ksys::phys::CharacterController* controller,
                                    const sead::Vector3f& dir);
void setCharacterControllerMoveSpeedPerFrame(ksys::phys::CharacterController* controller,
                                             f32 speed);
void dampLinearVelocity(ksys::act::Actor* actor, f32 ratio);
/// @param gravity Unused
void dampHorizontalLinearVelocity(ksys::act::Actor* actor, const sead::Vector3f& gravity,
                                  f32 ratio);
/// Uses the speed of the rideable to scale the motion.
/// @param rideable Optional
// 0x0000007100e7f698
void updateAnimalMotionFromAS(const Rideable* rideable, ksys::as::ASList* as_list,
                              ksys::phys::CharacterController* controller);
void applyAnimDrivenSpeedToCharacterController(ksys::as::ASList* as_list,
                                               ksys::phys::CharacterController* controller,
                                               f32 rate);
void ensureFreeMovingState(ksys::phys::CharacterController* controller);
void ensureJumpingState(ksys::phys::CharacterController* controller);
void ensureFreeMovingState(ksys::act::Actor* actor);
void ensureJumpingState(ksys::act::Actor* actor);
bool isInFreeMovingState(const ksys::phys::CharacterController* controller);
bool isOnGround(const ksys::phys::CharacterController* controller);
bool isInFreeMovingState(ksys::act::Actor* actor);
void dampCharacterUpwardVelocity(ksys::phys::CharacterController* controller, f32 ratio);
void dampCharacterControllerLinearVelocity(ksys::phys::CharacterController* controller, f32 ratio);
/// Does not change the velocity along the specified direction.
void dampCharacterControllerVelocityExceptAlongDir(ksys::phys::CharacterController* controller,
                                                   const sead::Vector3f& dir, f32 ratio);

ksys::phys::SystemGroupHandler* getActorGroupHandler(ksys::act::BaseProcLink* link,
                                                     ksys::phys::ContactLayerType type);
ksys::phys::SystemGroupHandler*
getActorGroupHandler(const ksys::act::ActorLinkConstDataAccess& accessor,
                     ksys::phys::ContactLayerType type);
/// Makes an actor use the same collision group handler as another actor.
void copyEntityGroupHandler(ksys::act::Actor* actor, ksys::act::Actor* other);
void copyEntityGroupHandler(ksys::act::Actor* actor, ksys::act::BaseProcLink* other);
void copySensorGroupHandler(ksys::act::Actor* actor, ksys::act::Actor* other);
void copySensorGroupHandler(ksys::act::Actor* actor, ksys::act::BaseProcLink* other);
void restoreEntityGroupHandler(ksys::act::Actor* actor);
void restoreSensorGroupHandler(ksys::act::Actor* actor);

bool isFavoriteEatTarget(ksys::act::Actor* actor, ksys::act::BaseProcLink* target);

void enableAllChemicalPowers(ksys::act::Actor* actor);
void disableAllChemicalPowers(ksys::act::Actor* actor);

/// Temporarily disables the gravity for an actor.
struct GravityDisabler {
    enum class State : s32 {
        None = 0,
        MotionTypeChanged = 1,
        GravityFactorChanged = 2,
    };

    bool disable(ksys::act::Actor* actor);
    void restore(ksys::act::Actor* actor);

    ksys::act::CCAccessor cc_accessor;
    f32 gravity_factor = 1.0f;
    State state = State::None;
};

/// @return whether the player can pick up the item (depending on whether there is space for it).
// 0x000000710073ba0c
bool itemCanGetPouch(ksys::act::Actor* item);
// 0x000000710073ba74
bool itemCanNotGetPouch(ksys::act::Actor* item);
/// Starts the event that is played when the player gets an item for the first time.
// 0x000000710073b870
bool triggerGetItemDemo(ksys::act::Actor* item, bool x, bool play_sound);
// 0x000000710073d1a4
void sendMessageToForSaleLinkTarget(ksys::act::Actor* actor, ksys::act::Actor* item);
void setActorStasisFlags10And4(ksys::act::Actor* actor);

}  // namespace uking::act
