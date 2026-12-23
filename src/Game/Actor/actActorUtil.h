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

}  // namespace uking::act
