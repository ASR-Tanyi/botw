#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Map/mapObject.h"

namespace al {
class ByamlIter;
}

namespace ksys::eco {
enum class AreaItemType;
}

namespace ksys::map {
class Object;
}

namespace ksys::phys {
class CharacterController;
class RigidBody;
}  // namespace ksys::phys

namespace ksys::act {

class Actor;
class ActorLinkConstDataAccess;
class AttClient;
class BaseProcAccessor;
class BaseProcLink;
class WeaponBase;

// 0x0000007100d39454
bool isAreaOrLinkTagOrOtherTag(const sead::SafeString& profile);

enum class ArrowType {
    /// Wooden arrows.
    Normal = 0,
    /// Bomb arrows.
    Bomb = 1,
    /// Ancient arrows.
    Ancient = 2,
    /// Fire arrows.
    Fire = 3,
    /// Ice arrows.
    Ice = 4,
    /// Shock arrows.
    Electric = 5,

    Invalid = -1,
};

/// Compendium type (図鑑 type).
enum class ZukanType {
    Animal = 0,
    Enemy = 1,
    /// Materials (素材).
    Sozai = 2,
    Weapon = 3,
    Other = 4,
    Invalid = 5,
};

bool hasTag(Actor* actor, const sead::SafeString& tag);
bool hasTag(BaseProcLink* link, const sead::SafeString& tag);
bool hasTag(const ActorLinkConstDataAccess& accessor, const sead::SafeString& tag);
bool hasTag(const sead::SafeString& actor, const sead::SafeString& tag);

bool hasTag(Actor* actor, u32 tag);
bool hasTag(BaseProcLink* link, u32 tag);
bool hasTag(const ActorLinkConstDataAccess& accessor, u32 tag);
bool hasTag(const sead::SafeString& actor, u32 tag);

/// Checks whether the actor has at least one of the specified tags.
/// @param tags A comma separated list of tags.
bool hasOneTagAtLeast(Actor* actor, const sead::SafeString& tags);
bool hasOneTagAtLeast(BaseProcLink* link, const sead::SafeString& tags);
bool hasOneTagAtLeast(const ActorLinkConstDataAccess& accessor, const sead::SafeString& tags);

bool shouldSkipSpawnWhenRaining(map::Object* obj);
bool shouldSkipSpawnIfGodForestOff(map::Object* obj);
bool shouldSkipSpawnGodForestActor(map::Object* obj);
bool shouldSkipSpawnFairy(map::Object* obj);
bool shouldSkipSpawnFairy(const sead::SafeString& actor);

/// Must be called before using any of the "should skip" functions above.
void initSpawnConditionGameDataFlags();

bool hasAnyRevivalTag(const sead::SafeString& actor);

bool hasStopTimerMiddleTag(Actor* actor);
bool hasStopTimerShortTag(Actor* actor);
bool canBeStasised(Actor* actor, bool force);

void highlightStasisableActors(bool on);

const char* arrowTypeToString(ArrowType idx);
ArrowType arrowTypeFromString(const sead::SafeString& name);

ZukanType getZukanType(al::ByamlIter* iter);
ZukanType getZukanType(Actor* actor);

/// Checks whether an actor is being controlled by an event.
inline bool isInDemoMaybe(const Actor* actor) {
    if (actor->get1a0())
        return true;
    const auto* object = actor->getMapObject();
    return object && object->getFlags0().isOn(map::Object::Flag0::_20000);
}

bool isPlayerProfile(const ActorLinkConstDataAccess& accessor);
bool isPlayerProfile(Actor* actor);
bool isPlayerProfile(BaseProcLink* link);

bool isCameraProfile(Actor* actor);

bool isNPCProfile(const ActorLinkConstDataAccess& accessor);
bool isNPCProfile(Actor* actor);
bool isNPCProfile(BaseProcLink* link);
bool isNPCOffPodFromWeapon(Actor* actor);

bool isDemoNPCProfile(Actor* actor);

bool isEnemyProfile(const ActorLinkConstDataAccess& accessor);
bool isEnemyProfile(Actor* actor);
bool isEnemyProfile(BaseProcLink* link);

bool isGuardianProfile(BaseProcLink* link);

bool isLargeEnemy(const ActorLinkConstDataAccess& accessor);
bool isLargeEnemy(Actor* actor);

bool isGanonBeast(const ActorLinkConstDataAccess& accessor);
bool isGanonBeast(BaseProcLink* link);

bool isNotLivingCreature(Actor* actor);
bool isNotLivingCreature(const ActorLinkConstDataAccess& accessor);
bool isNotLivingCreature(BaseProcLink* link);

bool isWeaponProfile(const ActorLinkConstDataAccess& accessor);
bool isWeaponProfile(const sead::SafeString& actor);
bool isWeaponProfile(Actor* actor);
bool isWeaponProfile(BaseProcLink* link);

bool isWeaponOrArmor(const ActorLinkConstDataAccess& accessor);
bool isWeaponOrArmor(Actor* actor);

bool isBulletProfile(const ActorLinkConstDataAccess& accessor);
bool isBulletProfile(Actor* actor);
bool isBulletProfile(BaseProcLink* link);

bool isHorseProfile(const ActorLinkConstDataAccess& accessor);
bool isHorseProfile(Actor* actor);
bool isHorseProfile(BaseProcLink* link);

bool isAttClientEnabled(Actor* actor, const sead::SafeString& client);
bool isGrabAttClientEnabled(void* x, BaseProcLink* link);

bool isStalfosParts(BaseProcLink* link);

bool isDoor(const ActorLinkConstDataAccess& accessor);
bool isDoor(BaseProcLink* link);

bool isPreyOrSwarm(const ActorLinkConstDataAccess& accessor);
bool isPreyOrSwarm(Actor* actor);
bool isPreyOrSwarm(BaseProcLink* link);

bool isWolfOrBear(const ActorLinkConstDataAccess& accessor);
bool isWolfOrBear(Actor* actor);
bool isWolfOrBear(BaseProcLink* link);

bool isRope(Actor* actor);
bool isRope(BaseProcLink* link);

bool isTreeOrScaffoldOrSignboard(Actor* actor);

bool isAlive(BaseProcLink* link);

/// Checks whether an actor has a "for sale" map link.
bool itemIsForSale(Actor* actor);
/// Checks whether a map object has a "for sale" link.
bool hasForSaleLink(map::Object* object);

/// Checks whether a position is visible to the camera (ignoring any obstacles).
// 0x0000007100d8c4f8
bool isPosInCameraFrustum(const sead::Vector3f& pos);

bool isAirOctaPlatform(const sead::SafeString& name);
bool isAirOctaWoodPlatformDlc(const sead::SafeString& name);

const sead::SafeString& getDefaultDropActor();

void getRevivalGridPosition(const sead::Vector3f& pos, int* col1, int* row1, int* col2, int* row2);

bool enableAttClient(Actor* actor, const sead::SafeString& client);
bool disableAttClient(Actor* actor, const sead::SafeString& client);
void enableAllAttClients(Actor* actor);
void disableAllAttClients(Actor* actor);
// 0x0000007100d1336c
bool sub_7100D1336C(const ActorLinkConstDataAccess* accessor, s32 a2);
// 0x0000007100d135a0
f32 sub_7100D135A0(const ActorLinkConstDataAccess* accessor, s32 a2);
// 0x0000007100ee428c
void callGetDemoHandler(Actor* actor, const sead::SafeString& name);
AttClient* getAttClientByName(Actor* actor, const sead::SafeString& client);
const AttClient* getAttClientByName(const Actor* actor, const sead::SafeString& client);
void setEnabledTalkAndLockOn(Actor* actor, bool enabled);

bool getSameGroupActorName(sead::SafeString* name, BaseProcLink* link);
bool getSameGroupActorName(sead::SafeString* name, Actor* actor);
bool getSameGroupActorName(sead::SafeString* name, const sead::SafeString& default_value,
                           al::ByamlIter* actor_info);
bool getSameGroupActorName(sead::SafeString* name, const sead::SafeString& actor_name);

s32 getSelectedChoiceIdx(s32 max, const char* query_name);

bool getRandomAreaItem(sead::SafeString* item, const eco::AreaItemType& type,
                       const sead::Vector3f& pos);
/// Acquires an actor that is linked to `actor` on the map.
void findLinkedActor(BaseProcAccessor* accessor, Actor* actor, const sead::SafeString& name);
/// Stubbed function that has something to do with map objects. Always returns null.
void* sub_7100EE2258(map::Object* object, bool a2);
/// Acquires the actor that is linked to the specified actor with a SensorBlind link.
void acquireSensorBlindActor(ActorLinkConstDataAccess* accessor, Actor* actor);
/// Acquires the actor that owns the body.
void acquireBodyActor(ActorLinkConstDataAccess* accessor, phys::RigidBody* body);
/// @return whether the body belongs to a player and is not the sensor that is used for areas.
bool isPlayerNonAreaSensorBody(phys::RigidBody* body);
/// Gets the name and the unique name of the placement object of an actor (for debugging).
void getPlacementNameAndUniqueName(Actor* actor, sead::BufferedSafeString* name,
                                   sead::BufferedSafeString* unique_name);

/// Gets the name of the actor that should be used at a position instead of an ecosystem actor.
/// @return false if there is no such actor.
bool getEcosystemActorName(sead::SafeString* name, const sead::SafeString& actor_name,
                           const sead::Vector3f& pos);
bool isInSatoriMountainArea(const sead::Vector3f& pos);

const sead::SafeString& getStr_Atk();
const sead::SafeString& getStr_Tgt();
const sead::SafeString& getStr_Body();
const sead::SafeString& getStr_Chemical();
const sead::SafeString& getStr_EntitySensor();
const sead::SafeString& getStr_Secure();
const sead::SafeString& getStr_Lod();
const sead::SafeString& getStr_CameraCheck();
const sead::SafeString& getStr_GeneralSensor();

/// Returns the name of the bone that holds a weapon.
// 0x0000007100efd8e4
bool sub_7100EFD8E4(Actor* actor);
// These get an offset from the parameters of a weapon.
// 0x0000007100efa114
void sub_7100EFA114(const ActorLinkConstDataAccess& weapon, sead::Vector3f* offset);
// 0x0000007100efa23c
void sub_7100EFA23C(const ActorLinkConstDataAccess& weapon, sead::Vector3f* offset);
// 0x0000007100efa364
void sub_7100EFA364(const ActorLinkConstDataAccess& weapon, sead::Vector3f* offset);
// 0x0000007100efa48c
void sub_7100EFA48C(const ActorLinkConstDataAccess& weapon, sead::Vector3f* offset);
const sead::SafeString& getWeaponBoneNameMaybe(Actor* actor, s32 weapon_idx);
// 0x0000007100edd26c
const sead::SafeString& getWeaponEquipBoneNameMaybe(Actor* actor, s32 weapon_idx);
// 0x0000007100ef28d4
WeaponBase* createWeaponND(const char* name, const sead::Matrix34f& mtx, f32 scale, void* a4,
                           bool a5, bool a6, s32 task_lane_id);
// 0x0000007100d0feac
bool isStruckByLightning(const ActorLinkConstDataAccess& accessor);
// 0x0000007100d14250
bool sub_7100D14250(const ActorLinkConstDataAccess& accessor);
// 0x0000007100d150e8
void sub_7100D150E8(ActorLinkConstDataAccess* accessor, Actor* actor);

void addBodyGroupToWorld(Actor* actor, const sead::SafeString& group_name);
void addMainBodyToWorld(Actor* actor);
void removeMainBodyFromWorld(Actor* actor);
void addTgtBodiesToWorld(Actor* actor);
void sub_7100EE54E8(Actor* actor);
void removeTgtBodiesFromWorld(Actor* actor);
void sub_7100EE56C0(Actor* actor);
void setPhysicsPosition(Actor* actor, const sead::Vector3f& pos);
void setPhysicsTransform(Actor* actor, const sead::Matrix34f& mtx);
void setPhysicsLinearVelocity(Actor* actor, const sead::Vector3f& velocity);
void setPhysicsAngularVelocity(Actor* actor, const sead::Vector3f& velocity);
void applyPhysicsLinearImpulse(Actor* actor, const sead::Vector3f& impulse);
void setPhysicsMtx(Actor* actor, const sead::Matrix34f& mtx);
void setPhysicsMtxTranslation(Actor* actor, const sead::Vector3f& translation);
/// Get the gravity acceleration that applies to an actor, taking its gravity factor into account.
void getGravity(sead::Vector3f* gravity, Actor* actor);
/// Same as getGravity, but in units per frame^2 (at 30 FPS).
void getGravityPerFrame(sead::Vector3f* gravity, Actor* actor);
// These take velocities in units per frame (at 30 FPS).
void setLinearVelocityPerFrame(phys::CharacterController* controller,
                               const sead::Vector3f& velocity);
void setAngularVelocityPerFrame(phys::CharacterController* controller,
                                const sead::Vector3f& velocity);
void setLinearVelocityPerFrame(phys::RigidBody* body, const sead::Vector3f& velocity);
void setAngularVelocityPerFrame(phys::RigidBody* body, const sead::Vector3f& velocity);

}  // namespace ksys::act
