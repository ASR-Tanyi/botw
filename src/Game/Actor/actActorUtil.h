#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Physics/System/physRayCast.h"

namespace ksys::act {
class Actor;
class ActorLinkConstDataAccess;
class BaseProcLink;
}  // namespace ksys::act

namespace ksys::map {
class Object;
}

namespace ksys::phys {
class RayCastForRequest;
}

namespace uking::act {

class DamageManagerBase;
class PlayerBase;
enum class WeaponType;

bool isPlayerDead();
bool isPlayerDamageOrDeathActionActiveMaybe();
bool isSlowTimeMaybe();
bool isPlayerSlowTimeActive();
const sead::Vector3f& getPlayerPosition();
const sead::Matrix34f& getPlayerMtx();
/// Returns the player link, or a dummy link if PlayerInfo has not been created yet.
ksys::act::BaseProcLink& getPlayerLink();
ksys::act::Actor* getPlayerActorOrNull();

bool isActorDeadOrDying(ksys::act::Actor* actor);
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
/// Returns an empty string if the actor is not a weapon.
const sead::SafeString& getWeaponSubType(ksys::act::Actor* actor);
const sead::SafeString& getWeaponSubType(ksys::act::BaseProcLink* link);
const sead::SafeString& getWeaponSubType(const ksys::act::ActorLinkConstDataAccess& accessor);

void getActorGravity(sead::Vector3f* gravity, ksys::act::Actor* actor);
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

// Ray casts. All output parameters are optional, and y_offset is added to both ends of the ray.
// These return true if something was hit.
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

}  // namespace uking::act
