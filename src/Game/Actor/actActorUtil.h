#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>

namespace ksys::act {
class Actor;
class BaseProcLink;
}  // namespace ksys::act

namespace uking::act {

class DamageManagerBase;
class PlayerBase;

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

}  // namespace uking::act
