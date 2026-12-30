#include "Game/Actor/actActorUtil.h"
#include <limits>
#include "Game/AOC/aocHardModeManager.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/Damage/actDamageMgr.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/Query/queryCheckDeadlyQuestEscapeTiming.h"
#include "Game/Actor/actAwarenessFilters.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actWeapon.h"
#include "Game/gameRayCastUtil.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actRayCastUtil.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Chemical/chmObjectSet.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/NavMesh/physHavokAI.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Physics/System/physRayCastForRequest.h"
#include "KingSystem/Resource/Actor/resResourceDamageParam.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectBow.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectEnemy.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectEnemyRace.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGiantArmorSlot.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectItem.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectLargeSword.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectNpcEquipment.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectShield.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectSmallSword.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectSpear.h"
#include "KingSystem/System/StageInfo.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Terrain/teraSystem.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::act {

static const ksys::res::GParamList* getGParamList(ksys::act::Actor* actor) {
    return actor->getParam()->getRes().mGParamList;
}

bool isPlayerDead() {
    auto* info = PlayerInfo::instance();
    if (!info)
        return true;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&info->getPlayerLink(), &accessor);
    return PlayerBase::isDead(accessor);
}

bool isPlayerDamageOrDeathActionActiveMaybe() {
    auto* info = PlayerInfo::instance();
    if (!info)
        return true;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&info->getPlayerLink(), &accessor);
    return PlayerBase::isDamageOrDeathActionActiveMaybe(accessor);
}

bool isSlowTimeMaybe() {
    auto* vfr = ksys::VFR::instance();
    if (vfr && vfr->getTimeMultiplier(0) < 1.0f)
        return true;

    auto* info = PlayerInfo::instance();
    if (!info)
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&info->getPlayerLink(), &accessor);
    return PlayerBase::isSlowStartInterval(accessor);
}

bool isPlayerSlowTimeActive() {
    auto* info = PlayerInfo::instance();
    if (!info)
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&info->getPlayerLink(), &accessor);
    return PlayerBase::isSlowTimeActiveMaybe(accessor);
}

const sead::Vector3f& getPlayerPosition() {
    auto* info = PlayerInfo::instance();
    if (!info)
        return sead::Vector3f::zero;
    return info->getPlayerPos();
}

const sead::Matrix34f& getPlayerMtx() {
    auto* info = PlayerInfo::instance();
    if (!info)
        return sead::Matrix34f::ident;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&info->getPlayerLink(), &accessor);
    return accessor.getActorMtx();
}

ksys::act::BaseProcLink& getPlayerLink() {
    auto* info = PlayerInfo::instance();
    if (!info)
        return ksys::act::getDummyBaseProcLink();
    return info->getPlayerLink();
}

bool isActorDeadOrDying(ksys::act::Actor* actor) {
    bool dead = false;

    if (auto* damage_mgr = getDamageManager(actor))
        dead = damage_mgr->getField54() > 27;

    auto* chemical = actor->getChemical();
    if (chemical && chemical->getNumObjects() >= 0)
        dead |= chemical->isBurntOutMaybe();

    if (actor->getProfile() != "CapturedActor" || actor->getDropData()) {
        const s32* life = actor->getLife();
        dead |= life && *life <= 0;
    }

    dead |= actor->isFadeOutDeleting();
    return dead;
}

DamageManagerBase* getDamageManager(ksys::act::Actor* actor) {
    return sead::DynamicCast<DamageMgr>(actor->getDamageMgr());
}

ksys::act::Actor* getPlayerActorOrNull() {
    auto* info = PlayerInfo::instance();
    if (!info)
        return nullptr;
    return info->getPlayer_();
}

s32 getGrassHeightAtPos(f32* height, const sead::Vector3f& pos) {
    auto* tera = ksys::tera::System::instance();
    if (!tera || !tera->checkFlag2())
        return 0;
    return tera->getGrass()->calcHeight(height, {pos.x, pos.z});
}

s32 getTerrainHeight(f32* height, const sead::Vector3f& pos) {
    auto* placement_mgr = ksys::map::PlacementMgr::instance();
    if (!placement_mgr)
        return 0;

    auto* scene = placement_mgr->mTeraScene;
    if (!scene)
        return 0;

    return ksys::tera::calcTerrainHeight(height, {pos.x, pos.z}, scene);
}

s32 getGrassHeightIfPosInGrass(f32* height, const sead::Vector3f& pos) {
    f32 grass_height = 0.0f;
    f32 terrain_height = 0.0f;

    const s32 grass_result = getGrassHeightAtPos(&grass_height, pos);
    if (grass_result == 0) {
        *height = 0.0f;
        return 0;
    }

    const s32 terrain_result = getTerrainHeight(&terrain_height, pos);
    *height = pos.y - terrain_height < grass_height * 1.2f ? grass_height : 0.0f;
    return grass_result == 2 && terrain_result == 2 ? 2 : 1;
}

bool getTerrainMaterialNearPos(s32* material, const sead::Vector3f& pos, f32 max_distance) {
    f32 terrain_height = 0.0f;
    if (getTerrainHeight(&terrain_height, pos) == 0)
        return false;

    if (sead::Mathf::abs(pos.y - terrain_height) > max_distance)
        return false;

    auto* scene = ksys::map::PlacementMgr::instance()->mTeraScene;
    ksys::tera::MaterialIndices indices;
    if (!scene || !ksys::tera::calcMaterialIndices(&indices, {pos.x, pos.z}, scene, false))
        return false;

    *material = scene->getMaterial(indices.getMainIndex());
    return true;
}

s32 getWaterHeight(f32* height, const sead::Vector3f& pos) {
    auto* placement_mgr = ksys::map::PlacementMgr::instance();
    if (!placement_mgr)
        return 0;

    auto* scene = placement_mgr->mTeraScene;
    if (!scene)
        return 0;

    return ksys::tera::calcWaterHeight(height, {pos.x, pos.z}, scene);
}

static sead::Vector3f getNaNVector() {
    constexpr f32 nan = std::numeric_limits<f32>::quiet_NaN();
    return {nan, nan, nan};
}

bool checkNavMeshLineOfSightTo(ksys::act::Actor* actor, const sead::Vector3f& to,
                               sead::Vector3f* hit_pos, f32 radius, s32 a5) {
    return checkNavMeshLineOfSight(actor, getNaNVector(), to, nullptr, hit_pos, radius, -1.0f, a5,
                                   true, -1.0f);
}

void removeMtx34Scale(sead::Matrix34f* out, const sead::Matrix34f& mtx) {
    for (s32 i = 0; i < 3; ++i) {
        sead::Vector3f base;
        mtx.getBase(base, i);
        base.normalize();
        out->setBase(i, base);
    }
    out->setTranslation(mtx.getTranslation());
}

bool calcJumpSpeedAndTimeForHeight(f32* speed, f32* time, const sead::Vector3f& pos,
                                   const sead::Vector3f& target, const sead::Vector3f& gravity,
                                   f32 height) {
    sead::Vector3f gravity_dir = gravity;
    const f32 gravity_accel = gravity_dir.normalize();

    sead::Vector3f diff = target;
    diff -= pos;

    // Jump a bit higher than necessary.
    const f32 jump_height = height * 1.1f;
    if (jump_height < 0.0f || jump_height < -diff.dot(gravity_dir) ||
        sead::Mathf::equalsEpsilon(0.0f, gravity_accel)) {
        *speed = 0.0f;
        *time = 0.0f;
        return false;
    }

    const f32 half_accel = gravity_accel * 0.5f;
    const f32 rise_time = sead::Mathf::sqrt(jump_height / half_accel);
    const f32 fall_time = sead::Mathf::sqrt((jump_height + diff.dot(gravity_dir)) / half_accel);
    *time = rise_time + fall_time;
    *speed = ksys::util::calcLengthOnPlane(diff, gravity_dir) / *time;
    return true;
}

bool calcJumpFrameCountAndHorizontalSpeed(f32* speed, f32* frame_count, const sead::Vector3f& pos,
                                          const sead::Vector3f& target,
                                          const sead::Vector3f& gravity, f32 jump_speed) {
    const f32 gravity_accel = gravity.length();
    const f32 distance = sead::Vector2f(target.x - pos.x, target.z - pos.z).length();

    f32 y = pos.y;
    *frame_count = 0.0f;

    while (jump_speed > 0.0f) {
        y += jump_speed;
        jump_speed -= gravity_accel;
        *frame_count += 1.0f;
    }

    if (target.y >= y) {
        *speed = distance / *frame_count;
        return false;
    }

    while (y > target.y) {
        *frame_count += 1.0f;
        y += jump_speed;
        jump_speed -= gravity_accel;
    }

    *speed = distance / *frame_count;
    return true;
}

f32 calcJumpSpeedForHeight(const sead::Vector3f& gravity, f32 height) {
    return sead::Mathf::sqrt(2.0f * gravity.length() * height);
}

f32 calcJumpDurationForHeight(const sead::Vector3f& gravity, f32 height) {
    const f32 gravity_accel = gravity.length();
    if (sead::Mathf::equalsEpsilon(gravity_accel, 0.0f))
        return sead::Mathf::infinity();
    return sead::Mathf::sqrt(height * 8.0f / gravity_accel);
}

// NON_MATCHING: the original also calculates the length of diff but never uses it.
[[gnu::noinline]] bool calcProjectileLaunchAngles(f32* angle1, const sead::Vector3f& pos,
                                                  const sead::Vector3f& target, f32 speed,
                                                  f32 gravity, f32* angle2) {
    const sead::Vector3f diff = target - pos;
    const f32 distance_xz = sead::Mathf::sqrt(diff.x * diff.x + diff.z * diff.z);

    if (gravity == 0.0f) {
        *angle1 = sead::Mathf::atan2(diff.y, distance_xz);
        if (angle2)
            *angle2 = *angle1;
        return true;
    }

    if (sead::Mathf::equalsEpsilon(distance_xz, 0.0f)) {
        f32 angle;
        if (sead::Mathf::equalsEpsilon(diff.y, 0.0f))
            angle = sead::Mathf::pi() / 4.0f;
        else
            angle = diff.y > 0.0f ? sead::Mathf::piHalf() : -sead::Mathf::piHalf();
        *angle1 = angle;
        if (angle2)
            *angle2 = angle;
        return false;
    }

    // Solve the trajectory equation (which is a quadratic equation in tan(angle)).
    const f32 a = 1.0f / (distance_xz * distance_xz * gravity / (2.0f * (speed * speed)));
    const f32 discriminant = diff.y * a + distance_xz * distance_xz * 0.25f * (a * a) - 1.0f;
    if (discriminant < 0.0f) {
        *angle1 = sead::Mathf::pi() / 4.0f;
        if (angle2)
            *angle2 = sead::Mathf::pi() / 4.0f;
        return false;
    }

    *angle1 = sead::Mathf::atan(-sead::Mathf::sqrt(discriminant) - distance_xz * a * 0.5f);
    if (angle2)
        *angle2 = sead::Mathf::atan(sead::Mathf::sqrt(discriminant) - distance_xz * a * 0.5f);
    return true;
}

bool calcProjectileLaunchVelocity(sead::Vector3f* velocity, const sead::Vector3f& pos,
                                  const sead::Vector3f& target, f32 speed, f32 gravity) {
    f32 pitch;
    const bool reachable = calcProjectileLaunchAngles(&pitch, pos, target, speed, gravity);

    sead::Vector3f dir = target;
    dir -= pos;
    ksys::util::projectOnPlane(&dir, dir, sead::Vector3f::ey);
    dir.normalize();
    const f32 yaw = sead::Mathf::atan2(dir.x, dir.z);

    sead::Matrix34f rotation;
    rotation.makeR({-pitch, yaw, 0.0f});
    sead::Vector3f result = sead::Vector3f::ez;
    result *= speed;
    result.rotate(rotation);
    *velocity = result;
    velocity->y -= gravity;
    return reachable;
}

const sead::SafeString& getGiantArmorSlotRigidBodyName(ksys::act::Actor* actor, s32 slot) {
    switch (slot) {
    case 0:
        return getGParamList(actor)->getGiantArmorSlot()->getSlot0RigidBody();
    case 1:
        return getGParamList(actor)->getGiantArmorSlot()->getSlot1RigidBody();
    case 2:
        return getGParamList(actor)->getGiantArmorSlot()->getSlot2RigidBody();
    case 3:
        return getGParamList(actor)->getGiantArmorSlot()->getSlot3RigidBody();
    default:
        return sead::SafeString::cEmptyString;
    }
}

const sead::SafeString& getGiantArmorSlotNodeName(ksys::act::Actor* actor, s32 slot) {
    switch (slot) {
    case 0:
        return getGParamList(actor)->getGiantArmorSlot()->getSlot0Node();
    case 1:
        return getGParamList(actor)->getGiantArmorSlot()->getSlot1Node();
    case 2:
        return getGParamList(actor)->getGiantArmorSlot()->getSlot2Node();
    case 3:
        return getGParamList(actor)->getGiantArmorSlot()->getSlot3Node();
    default:
        return sead::SafeString::cEmptyString;
    }
}

const sead::SafeString& getGiantArmorSlotDefaultActorName(ksys::act::Actor* actor, s32 slot) {
    switch (slot) {
    case 0:
        return getGParamList(actor)->getGiantArmorSlot()->getSlot0DefaultActorName();
    case 1:
        return getGParamList(actor)->getGiantArmorSlot()->getSlot1DefaultActorName();
    case 2:
        return getGParamList(actor)->getGiantArmorSlot()->getSlot2DefaultActorName();
    case 3:
        return getGParamList(actor)->getGiantArmorSlot()->getSlot3DefaultActorName();
    default:
        return sead::SafeString::cEmptyString;
    }
}

const sead::SafeString& getNpcEquipName(ksys::act::Actor* actor, s32 slot) {
    switch (slot) {
    case 0:
        return getGParamList(actor)->getNpcEquipment()->getEquipName1();
    case 1:
        return getGParamList(actor)->getNpcEquipment()->getEquipName2();
    case 2:
        return getGParamList(actor)->getNpcEquipment()->getEquipName3();
    case 3:
        return getGParamList(actor)->getNpcEquipment()->getEquipName4();
    default:
        return sead::SafeString::cEmptyString;
    }
}

f32 getEnemyRaceWeaponScaleByType(ksys::act::Actor* actor, const WeaponType& type) {
    switch (type) {
    case WeaponType::SmallSword:
        return getGParamList(actor)->getEnemyRace()->getWeaponScaleSmallSword();
    case WeaponType::LargeSword:
        return getGParamList(actor)->getEnemyRace()->getWeaponScaleLargeSword();
    case WeaponType::Spear:
        return getGParamList(actor)->getEnemyRace()->getWeaponScaleSpear();
    case WeaponType::Bow:
        return getGParamList(actor)->getEnemyRace()->getWeaponScaleBow();
    case WeaponType::Shield:
        return getGParamList(actor)->getEnemyRace()->getWeaponScaleShield();
    default:
        return 1.0f;
    }
}

const sead::SafeString& getWeaponSubType(ksys::act::Actor* actor) {
    auto* weapon = sead::DynamicCast<Weapon>(actor);
    if (!weapon)
        return sead::SafeString::cEmptyString;

    switch (weapon->getType()) {
    case WeaponType::SmallSword:
        return getGParamList(weapon)->getSmallSword()->getWeaponSubType();
    case WeaponType::LargeSword:
        return getGParamList(weapon)->getLargeSword()->getWeaponSubType();
    case WeaponType::Spear:
        return getGParamList(weapon)->getSpear()->getWeaponSubType();
    case WeaponType::Bow:
        return getGParamList(weapon)->getBow()->getWeaponSubType();
    case WeaponType::Shield:
        return getGParamList(weapon)->getShield()->getWeaponSubType();
    default:
        return sead::SafeString::cEmptyString;
    }
}

const sead::SafeString& getWeaponSubType(ksys::act::BaseProcLink* link) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    return getWeaponSubType(accessor);
}

const sead::SafeString& getWeaponSubType(const ksys::act::ActorLinkConstDataAccess& accessor) {
    ksys::act::ActorLinkConstDataAccess weapon;
    weapon.acquireActor(accessor);

    switch (Weapon::getWeaponType(weapon)) {
    case WeaponType::SmallSword:
        return accessor.getGParamList()->getSmallSword()->getWeaponSubType();
    case WeaponType::LargeSword:
        return accessor.getGParamList()->getLargeSword()->getWeaponSubType();
    case WeaponType::Spear:
        return accessor.getGParamList()->getSpear()->getWeaponSubType();
    case WeaponType::Bow:
        return accessor.getGParamList()->getBow()->getWeaponSubType();
    case WeaponType::Shield:
        return accessor.getGParamList()->getShield()->getWeaponSubType();
    default:
        return sead::SafeString::cEmptyString;
    }
}

void getActorGravity(sead::Vector3f* gravity, ksys::act::Actor* actor) {
    ksys::act::getGravity(gravity, actor);
}

void getActorGravityPerFrame(sead::Vector3f* gravity, ksys::act::Actor* actor) {
    ksys::act::getGravityPerFrame(gravity, actor);
}

f32 getActorGravityFactor(ksys::act::Actor* actor) {
    if (auto* controller = actor->getCharacterController())
        return controller->getGravityFactor();
    if (auto* body = actor->getMainBody())
        return body->getGravityFactor();
    return 1.0f;
}

void setActorGravityFactor(ksys::act::Actor* actor, f32 factor) {
    if (auto* controller = actor->getCharacterController())
        controller->setGravityFactor(factor);
    else if (auto* body = actor->getMainBody())
        body->setGravityFactor(factor);
}

bool isHorizontalDirWithinAngle(const sead::Vector3f& to, const sead::Vector3f& from,
                                const sead::Vector3f& dir, f32 angle) {
    sead::Vector3f diff = to;
    diff -= from;
    diff.y = 0.0f;
    diff.normalize();
    return diff.dot(dir) >= sead::Mathf::cos(angle);
}

bool isPosInMtxFrontConeHorizontal(const sead::Vector3f& pos, const sead::Matrix34f& mtx,
                                   f32 angle) {
    sead::Vector3f front;
    mtx.getBase(front, 2);
    const sead::Vector3f mtx_pos = mtx.getTranslation();
    front.y = 0.0f;
    front.normalize();

    sead::Vector3f diff = pos;
    diff -= mtx_pos;
    diff.y = 0.0f;
    diff.normalize();

    return front.dot(diff) >= sead::Mathf::cos(angle);
}

static bool rayCastLineOfSight(const sead::Vector3f& from, const sead::Vector3f& to, f32 y_offset) {
    sead::Vector3f start = from;
    sead::Vector3f end = to;
    start.y += y_offset;
    end.y += y_offset;

    ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
    ksys::act::enableGroundLayers(&query);
    query.setStartAndEnd(start, end);
    query.setGroundHit(ksys::phys::GroundHit::LineOfSight);
    return query.worldRayCast(ksys::phys::ContactLayerType::Entity);
}

bool isPosInConeAndUnobstructed(const sead::Vector3f& pos, const sead::Vector3f& eye_pos,
                                const sead::Vector3f& dir, f32 max_distance, f32 min_height,
                                f32 max_height, f32 angle, f32 min_distance, f32 y_offset) {
    sead::Vector3f diff = pos;
    diff -= eye_pos;
    const f32 height = diff.y;
    diff.y = 0.0f;
    const f32 distance = diff.normalize();

    const f32 dot = diff.dot(dir);
    const f32 cos_angle = sead::Mathf::cos(angle);
    if (distance > min_distance && dot < cos_angle)
        return false;
    if (height < min_height || height > max_height || distance > max_distance)
        return false;

    return !rayCastLineOfSight(eye_pos, pos, y_offset);
}

static bool isPosInMtxFrontConeAndUnobstructed(const sead::Vector3f& pos,
                                               const sead::Matrix34f& mtx, f32 max_distance,
                                               f32 min_height, f32 max_height, f32 angle,
                                               f32 min_distance, f32 y_offset) {
    sead::Vector3f mtx_pos;
    mtx.getTranslation(mtx_pos);
    return isPosInConeAndUnobstructed(pos, mtx_pos, mtx.getBase(2), max_distance, min_height,
                                      max_height, angle, min_distance, y_offset);
}

bool isPosInConeAndReachable(ksys::act::Actor* actor, const sead::Vector3f& pos,
                             const sead::Matrix34f& mtx, f32 max_distance, f32 min_height,
                             f32 max_height, f32 angle, f32 min_distance, f32 y_offset) {
    return actor &&
           isPosInMtxFrontConeAndUnobstructed(pos, mtx, max_distance, min_height, max_height, angle,
                                              min_distance, y_offset) &&
           checkNavMeshLineOfSight(actor, getNaNVector(), pos, nullptr, nullptr, -1.0f, -1.0f, -1,
                                   true, -1.0f);
}

bool checkNavMeshLineOfSightTo(ksys::act::Actor* actor, const sead::Vector3f& to,
                               sead::Vector3f* hit_pos, s32 a4) {
    return checkNavMeshLineOfSight(actor, getNaNVector(), to, nullptr, hit_pos, -1.0f, -1.0f, a4,
                                   true, -1.0f);
}

bool isEnemyFightingMaybe(ksys::act::Actor* actor, bool a2) {
    if (!sead::IsDerivedFrom<Enemy>(actor))
        return false;

    const s32 state = ai::getEnemyTargetStateMaybe(actor);
    if (!ksys::act::isEnemyProfile(actor))
        return false;
    return state == 2 || state == 5 || (state == 3 && a2);
}

bool isPosOnNavMesh(const sead::Vector3f& pos, f32 max_distance) {
    auto* havok_ai = ksys::phys::HavokAI::instance();
    if (!havok_ai)
        return false;

    sead::Vector3f closest_pos;
    return havok_ai->findClosestPos(&closest_pos, pos, max_distance).isValid();
}

static bool isTraversable(ksys::phys::NavMeshCharacter* character,
                          ksys::phys::NavCostModifier* cost_modifier, u8 type, s32 material) {
    if (cost_modifier)
        return cost_modifier->isTraversable(character, material, false, nullptr);

    const f32 cost = ksys::phys::getNavMeshCost(ksys::phys::NavMeshCharacterType(type), material);
    const bool is_infinite = sead::Mathf::abs(cost) > std::numeric_limits<f32>::max();
    return !is_infinite;
}

bool isActorOnTraversableNavMesh(ksys::act::Actor* actor) {
    auto* character = actor->getNavMeshCharacter();
    if (!character)
        return false;
    if (character->getMaterial() == 23)
        return false;
    return isTraversable(character, character->getCostModifier(), character->getType(),
                         character->getMaterial());
}

bool isPosOnTraversableNavMesh(ksys::act::Actor* actor, const sead::Vector3f& pos,
                               f32 max_distance) {
    auto* havok_ai = ksys::phys::HavokAI::instance();
    if (!havok_ai)
        return false;

    sead::Vector3f closest_pos;
    const auto face = havok_ai->findClosestPos(&closest_pos, pos, max_distance);
    if (!face.isValid())
        return false;

    auto* character = actor->getNavMeshCharacter();
    if (!character)
        return false;
    return isTraversable(character, character->getCostModifier(), character->getType(),
                         face.getMaterial());
}

static void getHitInfo(const ksys::phys::RayCast& ray_cast, sead::Vector3f* hit_pos,
                       sead::Vector3f* hit_normal, ksys::phys::MaterialMask* hit_material) {
    if (hit_pos)
        ray_cast.getHitPosition(hit_pos);
    if (hit_normal)
        ray_cast.getHitNormal(hit_normal);
    if (hit_material)
        *hit_material = ray_cast.getHitMaterialMask();
}

bool rayCastGroundAlongDir(sead::Vector3f* hit_pos, const sead::Vector3f& from,
                           const sead::Vector3f& dir, f32 distance) {
    sead::Vector3f to;
    to.set(from);
    to += dir * distance;
    return uking::rayCastGround(from, to, hit_pos, nullptr, nullptr);
}

bool rayCastGroundAndWater(const sead::Vector3f& from, const sead::Vector3f& to, f32 y_offset,
                           sead::Vector3f* hit_pos, sead::Vector3f* hit_normal,
                           ksys::phys::MaterialMask* hit_material) {
    sead::Vector3f start = from;
    sead::Vector3f end = to;
    start.y += y_offset;
    end.y += y_offset;

    ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
    ksys::act::enableGroundLayers(&query);
    ksys::act::enableWaterLayer(&query);
    query.setStartAndEnd(start, end);
    if (!query.worldRayCast(ksys::phys::ContactLayerType::Entity))
        return false;

    getHitInfo(query, hit_pos, hit_normal, hit_material);
    return true;
}

bool rayCastGroundObjectRope(const sead::Vector3f& from, const sead::Vector3f& to, f32 y_offset,
                             ksys::phys::RayCast::NormalCheckingMode mode, sead::Vector3f* hit_pos,
                             sead::Vector3f* hit_normal, ksys::phys::MaterialMask* hit_material) {
    sead::Vector3f start = from;
    sead::Vector3f end = to;
    start.y += y_offset;
    end.y += y_offset;

    ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
    ksys::act::enableGroundObjectRopeLayers(&query);
    query.setStartAndEnd(start, end);
    query.setNormalCheckingMode(mode);
    if (!query.worldRayCast(ksys::phys::ContactLayerType::Entity))
        return false;

    getHitInfo(query, hit_pos, hit_normal, hit_material);
    return true;
}

bool rayCastGroundObjectRope(const sead::Vector3f& from, const sead::Vector3f& to, f32 y_offset,
                             ksys::phys::RayCast::NormalCheckingMode mode, ksys::act::Actor* actor,
                             sead::Vector3f* hit_pos, sead::Vector3f* hit_normal,
                             ksys::phys::MaterialMask* hit_material) {
    sead::Vector3f start = from;
    sead::Vector3f end = to;
    start.y += y_offset;
    end.y += y_offset;

    ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
    ksys::act::enableGroundObjectRopeLayers(&query);
    query.setStartAndEnd(start, end);
    query.setNormalCheckingMode(mode);
    if (auto* handler = getActorGroupHandler(actor, ksys::phys::ContactLayerType::Entity))
        query.setGroupHandler(handler);
    if (!query.worldRayCast(ksys::phys::ContactLayerType::Entity))
        return false;

    getHitInfo(query, hit_pos, hit_normal, hit_material);
    return true;
}

ksys::phys::SystemGroupHandler* getActorGroupHandler(ksys::act::Actor* actor,
                                                     ksys::phys::ContactLayerType type) {
    if (!actor || !actor->getPhysics())
        return nullptr;
    return actor->getPhysics()->getGroupHandler(type);
}

bool rayCastGroundObject(const sead::Vector3f& from, const sead::Vector3f& to, f32 y_offset,
                         ksys::phys::RayCast::NormalCheckingMode mode, sead::Vector3f* hit_pos,
                         sead::Vector3f* hit_normal, ksys::phys::MaterialMask* hit_material) {
    sead::Vector3f start = from;
    sead::Vector3f end = to;
    start.y += y_offset;
    end.y += y_offset;

    ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
    ksys::act::enableGroundObjectLayers(&query);
    query.setStartAndEnd(start, end);
    query.setNormalCheckingMode(mode);
    if (!query.worldRayCast(ksys::phys::ContactLayerType::Entity))
        return false;

    getHitInfo(query, hit_pos, hit_normal, hit_material);
    return true;
}

bool rayCastGround(const sead::Vector3f& from, const sead::Vector3f& to, f32 y_offset,
                   sead::Vector3f* hit_pos, sead::Vector3f* hit_normal,
                   ksys::phys::MaterialMask* hit_material) {
    sead::Vector3f start = from;
    sead::Vector3f end = to;
    start.y += y_offset;
    end.y += y_offset;

    ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
    ksys::act::enableGroundLayers(&query);
    query.setStartAndEnd(start, end);
    if (!query.worldRayCast(ksys::phys::ContactLayerType::Entity))
        return false;

    getHitInfo(query, hit_pos, hit_normal, hit_material);
    return true;
}

bool rayCastGround(const sead::Vector3f& from, const sead::Vector3f& to, f32 y_offset,
                   ksys::phys::RayCast::NormalCheckingMode mode, sead::Vector3f* hit_pos,
                   sead::Vector3f* hit_normal, ksys::phys::MaterialMask* hit_material) {
    sead::Vector3f start = from;
    sead::Vector3f end = to;
    start.y += y_offset;
    end.y += y_offset;

    ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
    ksys::act::enableGroundLayers(&query);
    query.setStartAndEnd(start, end);
    query.setNormalCheckingMode(mode);
    if (!query.worldRayCast(ksys::phys::ContactLayerType::Entity))
        return false;

    getHitInfo(query, hit_pos, hit_normal, hit_material);
    return true;
}

bool rayCastGround(const sead::Vector3f& from, const sead::Vector3f& to, f32 y_offset,
                   ksys::phys::RayCast::NormalCheckingMode mode, ksys::act::Actor* actor,
                   sead::Vector3f* hit_pos, sead::Vector3f* hit_normal,
                   ksys::phys::MaterialMask* hit_material) {
    sead::Vector3f start = from;
    sead::Vector3f end = to;
    start.y += y_offset;
    end.y += y_offset;

    ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
    ksys::act::enableGroundLayers(&query);
    query.setStartAndEnd(start, end);
    query.setNormalCheckingMode(mode);
    if (auto* handler = getActorGroupHandler(actor, ksys::phys::ContactLayerType::Entity))
        query.setGroupHandler(handler);
    if (!query.worldRayCast(ksys::phys::ContactLayerType::Entity))
        return false;

    getHitInfo(query, hit_pos, hit_normal, hit_material);
    return true;
}

bool requestRayCastGround(ksys::phys::RayCastForRequest* ray_cast, const sead::Vector3f& from,
                          const sead::Vector3f& to, ksys::phys::RayCast::NormalCheckingMode mode) {
    if (ray_cast->isRequestQueued())
        return false;

    ray_cast->setStartAndEnd(from, to);
    ksys::act::enableGroundLayers(ray_cast);
    ray_cast->setNormalCheckingMode(mode);
    ray_cast->submitRequest(ksys::phys::ContactLayerType::Entity);
    return true;
}

bool GravityDisabler::disable(ksys::act::Actor* actor) {
    if (cc_accessor.changeMotionType(cc_accessor.getCharacterController(actor),
                                     ksys::act::MotionType::Hover)) {
        state = State::MotionTypeChanged;
        return true;
    }

    if (auto* body = actor->getMainBody()) {
        gravity_factor = body->getGravityFactor();
        body->setGravityFactor(0.0f);
        state = State::GravityFactorChanged;
        return true;
    }

    state = State::None;
    return false;
}

void GravityDisabler::restore(ksys::act::Actor* actor) {
    if (state == State::MotionTypeChanged) {
        cc_accessor.resetMotionType(cc_accessor.getCharacterController(actor));
    } else if (state == State::GravityFactorChanged) {
        if (auto* body = actor->getMainBody()) {
            body->setGravityFactor(gravity_factor);
            body->setMotionFlag(ksys::phys::RigidBody::MotionFlag::_20000);
        }
    }
    state = State::None;
}

// NON_MATCHING: regalloc and block order (the result is copied like in the function below)
bool checkNavMeshLineOfSight(const sead::Vector3f& from, const sead::Vector3f& to,
                             sead::Vector3f* start_pos, f32 tolerance, f32 height_tolerance) {
    ksys::phys::NavMeshLineOfSightResult result;
    auto* havok_ai = ksys::phys::HavokAI::instance();
    if (!havok_ai)
        return false;

    const bool reached = havok_ai->checkLineOfSight(from, to, &result, height_tolerance);
    sead::Vector3f actual_start;
    actual_start = result.start_pos.isNan() ? from : result.start_pos;
    if (start_pos)
        *start_pos = actual_start;
    if (reached)
        return true;

    const sead::Vector2f diff{to.x - result.start_pos.x, to.z - result.start_pos.z};
    return diff.length() <= tolerance && sead::Mathf::abs(to.y - actual_start.y) < height_tolerance;
}

// NON_MATCHING: one instruction is scheduled differently
bool checkNavMeshLineOfSightAlongDir(ksys::act::Actor* actor, const sead::Vector3f& from,
                                     const sead::Vector3f& dir, sead::Vector3f* start_pos,
                                     sead::Vector3f* hit_pos, f32 distance, s32 a10, f32 tolerance,
                                     f32 a8, f32 radius, bool a11) {
    const bool has_no_dir = dir == sead::Vector3f(0, 0, 0);
    const bool can_move = distance <= tolerance ? false : !has_no_dir;
    if (!can_move) {
        if (start_pos)
            start_pos->set(0, 0, 0);
        if (hit_pos) {
            if (from.isNan())
                actor->getMtx().getTranslation(*hit_pos);
            else
                hit_pos->set(from);
        }
        return true;
    }

    auto* character = actor->getNavMeshCharacter();
    if (!character) {
        if (start_pos)
            start_pos->set(0, 0, 0);
        if (hit_pos) {
            if (from.isNan())
                actor->getMtx().getTranslation(*hit_pos);
            else
                hit_pos->set(from);
        }
        return false;
    }

    ksys::phys::NavMeshLineOfSightResult result;
    ksys::phys::NavMeshLineOfSightQuery query;
    query.start = from;
    query._30 = a10;
    if (tolerance > 0)
        query.max_start_distance = tolerance;
    if (radius >= 0)
        query.radius = radius;

    sead::Vector3f start = from;
    if (start.isNan())
        actor->getMtx().getTranslation(start);

    query.dir = dir;
    query.distance = distance;
    const bool ok = character->checkLineOfSight(query, &result);
    sead::Vector3f actual_start;
    actual_start = result.start_pos.isNan() ? start : result.start_pos;

    bool reached = ok;
    const bool has_tolerance = tolerance > 0;
    if (!ok && has_tolerance) {
        sead::Vector3f end{dir.x, 0, dir.z};
        end.normalize();
        end *= distance;
        end += start;
        const sead::Vector2f diff{result.end_pos.x - end.x, result.end_pos.z - end.z};
        reached = !(diff.squaredLength() > tolerance * tolerance);
    }

    if (start_pos)
        *start_pos = actual_start;
    if (hit_pos) {
        if (ok)
            hit_pos->set(result.end_pos);
        else if (result.end_pos.isNan())
            hit_pos->set(start);
        else
            hit_pos->set(result.end_pos);
    }
    return reached;
}

// NON_MATCHING: one instruction is scheduled differently
bool checkNavMeshLineOfSight(ksys::act::Actor* actor, const sead::Vector3f& from,
                             const sead::Vector3f& to, sead::Vector3f* start_pos,
                             sead::Vector3f* hit_pos, f32 tolerance, f32 a7, s32 a9, bool a10,
                             f32 radius) {
    auto* character = actor->getNavMeshCharacter();
    if (!character) {
        if (start_pos)
            start_pos->set(0, 0, 0);
        if (hit_pos) {
            if (from.isNan())
                actor->getMtx().getTranslation(*hit_pos);
            else
                hit_pos->set(from);
        }
        return false;
    }

    ksys::phys::NavMeshLineOfSightResult result;
    ksys::phys::NavMeshLineOfSightQuery query;
    query.start = from;
    query._30 = a9;
    if (a7 > 0)
        query.max_start_distance = a7;
    if (radius >= 0)
        query.radius = radius;

    sead::Vector3f start = from;
    if (start.isNan())
        actor->getMtx().getTranslation(start);

    query.goal = to;
    const bool ok = character->checkLineOfSight(query, &result);
    sead::Vector3f actual_start;
    actual_start = result.start_pos.isNan() ? start : result.start_pos;

    sead::Vector3f end;
    bool reached;
    if (ok) {
        end = result.end_pos;
        reached = true;
    } else {
        if (result.hit_pos.isNan()) {
            end = start;
        } else if (result.end_pos.isNan()) {
            end = result.hit_pos;
            sead::Vector3f dir = to - start;
            dir.y = 0;
            const f32 distance = dir.normalize();
            checkNavMeshLineOfSightAlongDir(actor, from, dir, nullptr, &end, distance, a9, 0, a7,
                                            radius, false);
        } else if (result.start_pos.isNan()) {
            end = result.hit_pos;
        } else {
            end = result._18;
        }

        reached = false;
        if (tolerance > 0) {
            const sead::Vector2f diff{end.x - to.x, end.z - to.z};
            reached = !(diff.squaredLength() > tolerance * tolerance) &&
                      (!a10 || sead::Mathf::abs(to.y - end.y) < 2.0f);
        }
    }

    if (start_pos)
        *start_pos = actual_start;
    if (hit_pos)
        hit_pos->set(end);
    return reached;
}

bool checkNavMeshLineOfSight(ksys::act::Actor* actor, const sead::Vector3f& from,
                             const sead::Vector3f& to, sead::Vector3f* hit_pos) {
    return checkNavMeshLineOfSight(actor, from, to, nullptr, hit_pos, -1.0f, -1.0f, -1, true,
                                   -1.0f);
}

bool checkNavMeshLineOfSight(ksys::act::Actor* actor, const sead::Vector3f& from,
                             const sead::Vector3f& to, sead::Vector3f* hit_pos, f32 radius,
                             s32 a6) {
    return checkNavMeshLineOfSight(actor, from, to, nullptr, hit_pos, radius, -1.0f, a6, true,
                                   -1.0f);
}

bool checkNavMeshLineOfSightForActor(ksys::act::Actor* actor, const sead::Vector3f& from,
                                     const sead::Vector3f& to, sead::Vector3f* hit_pos, s32 a5) {
    return checkNavMeshLineOfSight(actor, from, to, nullptr, hit_pos, getNavMeshRadius(actor),
                                   -1.0f, a5, true, -1.0f);
}

bool checkNavMeshLineOfSightForActor(ksys::act::Actor* actor, const sead::Vector3f& from,
                                     const sead::Vector3f& to, sead::Vector3f* hit_pos,
                                     f32 extra_radius, s32 a6) {
    if (auto* character = actor->getNavMeshCharacter())
        extra_radius += character->getRadius();
    return checkNavMeshLineOfSight(actor, from, to, nullptr, hit_pos, extra_radius, -1.0f, a6, true,
                                   -1.0f);
}

bool checkNavMeshLineOfSightFromActor(ksys::act::Actor* actor, const sead::Vector3f& to,
                                      sead::Vector3f* hit_pos, f32 a3) {
    return checkNavMeshLineOfSight(actor, actor->getMtx().getTranslation(), to, nullptr, hit_pos,
                                   -1.0f, a3, -1, true, -1.0f);
}

bool checkNavMeshLineOfSightFromActor(ksys::act::Actor* actor, const sead::Vector3f& to,
                                      sead::Vector3f* hit_pos, f32 radius, f32 a4) {
    return checkNavMeshLineOfSight(actor, actor->getMtx().getTranslation(), to, nullptr, hit_pos,
                                   radius, a4, -1, true, -1.0f);
}

f32 getNavMeshRadius(ksys::act::Actor* actor) {
    auto* character = actor->getNavMeshCharacter();
    return character ? character->getRadius() : 0.0f;
}

bool checkNavMeshLineOfSightInDir(ksys::act::Actor* actor, const sead::Vector3f& from,
                                  const sead::Vector3f& to, sead::Vector3f* hit_pos, f32 tolerance,
                                  f32 a6, s32 a7) {
    sead::Vector3f dir = to - from;
    const f32 distance = sead::Vector2f(dir.x, dir.z).length();
    dir.normalize();
    return checkNavMeshLineOfSightAlongDir(actor, from, dir, nullptr, hit_pos, distance, a7,
                                           tolerance, a6, -1.0f, false);
}

bool checkNavMeshLineOfSightInDir(ksys::act::Actor* actor, const sead::Vector3f& to,
                                  sead::Vector3f* hit_pos, f32 tolerance, f32 a5, s32 a6) {
    sead::Vector3f dir = to - actor->getMtx().getTranslation();
    const f32 distance = sead::Vector2f(dir.x, dir.z).length();
    dir.normalize();
    return checkNavMeshLineOfSightAlongDir(actor, getNaNVector(), dir, nullptr, hit_pos, distance,
                                           a6, tolerance, a5, -1.0f, false);
}

bool checkNavMeshLineOfSightInDirForActor(ksys::act::Actor* actor, const sead::Vector3f& from,
                                          const sead::Vector3f& to, sead::Vector3f* hit_pos,
                                          f32 extra_tolerance, f32 a6, s32 a7) {
    sead::Vector3f dir = to - from;
    const f32 distance = sead::Vector2f(dir.x, dir.z).length();
    dir.normalize();
    if (auto* character = actor->getNavMeshCharacter())
        extra_tolerance += character->getRadius();
    return checkNavMeshLineOfSightAlongDir(actor, from, dir, nullptr, hit_pos, distance, a7,
                                           extra_tolerance, a6, -1.0f, false);
}

bool checkNavMeshLineOfSightAlongDir(ksys::act::Actor* actor, const sead::Vector3f& from,
                                     const sead::Vector3f& dir, sead::Vector3f* hit_pos,
                                     f32 distance, f32 tolerance, f32 a7, f32 radius, s32 a9) {
    return checkNavMeshLineOfSightAlongDir(actor, from, dir, nullptr, hit_pos, distance, a9,
                                           tolerance, a7, radius, false);
}

bool checkNavMeshLineOfSightAlongDir(ksys::act::Actor* actor, const sead::Vector3f& dir,
                                     sead::Vector3f* hit_pos, f32 distance, f32 tolerance, f32 a6,
                                     f32 radius, s32 a8) {
    return checkNavMeshLineOfSightAlongDir(actor, getNaNVector(), dir, nullptr, hit_pos, distance,
                                           a8, tolerance, a6, radius, false);
}

bool checkNavMeshLineOfSightAlongDir(ksys::act::Actor* actor, const sead::Vector3f& from,
                                     const sead::Vector3f& dir, sead::Vector3f* hit_pos,
                                     f32 distance, f32 tolerance, f32 a7, f32 start_distance) {
    if (start_distance < 0)
        start_distance = getNavMeshRadius(actor);

    if (start_distance >= distance) {
        if (hit_pos)
            *hit_pos = from;
        return false;
    }

    const sead::Vector3f start = dir * start_distance + from;
    return checkNavMeshLineOfSightAlongDir(actor, start, dir, nullptr, hit_pos,
                                           distance - start_distance, -1, tolerance, a7,
                                           start_distance, false);
}

bool isActorWithinDistance(ksys::act::Actor* actor, ksys::act::Actor* other, f32 distance) {
    const auto diff = actor->getMtx().getTranslation() - other->getMtx().getTranslation();
    return diff.length() <= distance;
}

bool isActorWithinDistance(ksys::act::Actor* actor, ksys::act::BaseProcLink* other, f32 distance) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(other, &accessor);
    const sead::Vector3f other_pos = accessor.getActorMtx().getTranslation();
    const auto diff = actor->getMtx().getTranslation() - other_pos;
    return diff.length() <= distance;
}

bool isActorWithinDistance(ksys::act::BaseProcLink* link, ksys::act::BaseProcLink* other,
                           f32 distance) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::ActorLinkConstDataAccess other_accessor;
    ksys::act::acquireActor(link, &accessor);
    ksys::act::acquireActor(other, &other_accessor);
    const auto diff =
        accessor.getActorMtx().getTranslation() - other_accessor.getActorMtx().getTranslation();
    return diff.length() <= distance;
}

bool isPosInActorFrontConeAndUnobstructed(ksys::act::Actor* actor, const sead::Vector3f& pos,
                                          f32 min_height, f32 max_height, f32 max_distance,
                                          f32 angle, f32 y_offset) {
    if (!actor)
        return false;

    const sead::Vector3f target = pos;
    const sead::Vector3f actor_pos = actor->getMtx().getTranslation();
    const sead::Vector3f front = actor->getMtx().getBase(2);

    sead::Vector3f diff = target - actor_pos;
    const f32 height = diff.y;
    diff.y = 0.0f;
    const f32 distance = diff.normalize();
    if (height < min_height || height > max_height || distance > max_distance)
        return false;
    if (front.dot(diff) >= sead::Mathf::cos(angle))
        return !rayCastGround(actor_pos, target, y_offset, nullptr, nullptr, nullptr);
    return false;
}

bool isPlayerInActorFrontConeAndUnobstructed(ksys::act::Actor* actor, f32 min_height,
                                             f32 max_height, f32 max_distance, f32 angle,
                                             f32 y_offset) {
    ksys::act::ActorLinkConstDataAccess player;
    PlayerInfo::acquirePlayer(&player);
    sead::Vector3f pos;
    player.getActorMtx().getTranslation(pos);
    return isPosInActorFrontConeAndUnobstructed(actor, pos, min_height, max_height, max_distance,
                                                angle, y_offset);
}

bool cannotSeeEnemyTarget(ksys::act::Actor* actor, f32 max_distance, f32 min_height,
                          f32 max_height) {
    sead::Vector3f dir;
    sead::Vector3f pos;
    if (auto* awareness = actor->getAwareness()) {
        auto* link = ai::getEnemyTargetLink(actor);
        if (!link)
            return true;

        SameActorFilter filter(*link);
        if (awareness->findNext(ksys::act::AwarenessSensorType::Sight, &filter))
            return false;
        awareness->getEyeMtxMaybe().getBase(dir, 2);
        pos = awareness->getEyePosMaybe();
    } else {
        actor->getMtx().getBase(dir, 2);
        actor->getMtx().getTranslation(pos);
    }
    return !isPosInConeAndUnobstructed(ai::getEnemyTargetAttentionPos(actor), pos, dir,
                                       max_distance, min_height, max_height, sead::Mathf::pi(),
                                       sead::Mathf::maxNumber(), 0);
}

const s32& getItemBuyingPrice(const ksys::act::ActorLinkConstDataAccess& accessor) {
    return accessor.getGParamList()->getItem()->mBuyingPrice.ref();
}

bool setIsPlayerPut(ksys::act::Actor* actor, bool is_player_put) {
    return actor->getRootAi()->setMapUnitParam("IsPlayerPut", is_player_put);
}

static bool isHardModeEnabled() {
    auto* hard_mode_mgr = aoc::HardModeManager::instance();
    return hard_mode_mgr && hard_mode_mgr->checkFlag(aoc::HardModeManager::Flag::EnableHardMode);
}

void onBigEnemyDefeated(ksys::act::Actor* actor) {
    if (!actor)
        return;

    auto* gdm = ksys::gdt::Manager::instance();
    if (!gdm)
        return;

    auto* object = actor->getMapObject();
    if (!object)
        return;

    const sead::SafeString& map_name = gdm->getMapName();
    const u32 hash_id = object->getHashId();
    sead::FormatFixedSafeString<128> flag("%s_IsDefeat_%s_%u", map_name.cstr(),
                                          actor->getName().cstr(), hash_id);
    if (isHardModeEnabled())
        flag.format("%s_IsDefeat_%s_%u", map_name.cstr(), object->getUnitConfigName(), hash_id);

    bool defeated = false;
    if (!gdm->getParam().get().getBool(&defeated, flag))
        return;
    if (defeated)
        return;

    if (ksys::act::hasTag(actor, ksys::act::tags::TeamGolem)) {
        if (map_name.include("AocField") ||
            ksys::act::hasTag(actor, ksys::act::tags::ExclusionDefeatFlagCount)) {
            return;
        }
        const s32 num = ksys::gdt::getFlag_DefeatedGolemNum();
        const s32 count = gdm->getParam().get().getBuffer()->getNumBoolFlagsForCategory0(10);
        if (num == count)
            ksys::gdt::increaseFlag_DefeatedGolemNum(1);
        else
            ksys::gdt::setFlag_DefeatedGolemNum(count + 1);
    } else if (ksys::act::hasTag(actor, ksys::act::tags::TeamForestGiant)) {
        if (map_name.include("AocField"))
            return;
        const s32 num = ksys::gdt::getFlag_DefeatedForestGiantNum();
        const s32 count = gdm->getParam().get().getBuffer()->getNumBoolFlagsForCategory0(8);
        if (num == count)
            ksys::gdt::increaseFlag_DefeatedForestGiantNum(1);
        else
            ksys::gdt::setFlag_DefeatedForestGiantNum(count + 1);
    } else if (actor->getProfile() == "Sandworm") {
        if (map_name.include("AocField") ||
            ksys::act::hasTag(actor, ksys::act::tags::ExclusionDefeatFlagCount)) {
            return;
        }
        const s32 num = ksys::gdt::getFlag_DefeatedSandwormNum();
        const s32 count = gdm->getParam().get().getBuffer()->getNumBoolFlagsForCategory0(9);
        if (num == count)
            ksys::gdt::increaseFlag_DefeatedSandwormNum(1);
        else
            ksys::gdt::setFlag_DefeatedSandwormNum(count + 1);
    }

    gdm->setBool(true, flag);
}

bool isDefeated(ksys::act::Actor* actor) {
    auto* gdm = ksys::gdt::Manager::instance();
    if (!actor || !gdm)
        return false;

    auto* object = actor->getMapObject();
    if (!object)
        return false;

    const sead::SafeString& map_name = gdm->getMapName();
    const u32 hash_id = object->getHashId();
    sead::FormatFixedSafeString<128> flag("%s_IsDefeat_%s_%u", map_name.cstr(),
                                          actor->getName().cstr(), hash_id);
    if (isHardModeEnabled())
        flag.format("%s_IsDefeat_%s_%u", map_name.cstr(), object->getUnitConfigName(), hash_id);

    bool defeated = false;
    gdm->getParam().get().getBool(&defeated, flag, false);
    return defeated;
}

bool isMonsterShopActivated(ksys::act::Actor* actor) {
    auto* gdm = ksys::gdt::Manager::instance();
    if (!actor || !gdm)
        return false;

    bool activated = false;
    if (ksys::act::hasTag(actor, ksys::act::tags::TeamGolem))
        gdm->getParam().get().getBool(&activated, "MamonoShop_BigEnemy_Golem_Activated");
    else if (ksys::act::hasTag(actor, ksys::act::tags::TeamForestGiant))
        gdm->getParam().get().getBool(&activated, "MamonoShop_BigEnemy_Giant_Activated");
    else if (actor->getProfile() == "Sandworm")
        gdm->getParam().get().getBool(&activated, "MamonoShop_BigEnemy_Sandworm_Activated");
    return activated;
}

void incrementDefeatedCount(ksys::act::Actor* actor) {
    if (!actor)
        return;

    auto* gdm = ksys::gdt::Manager::instance();
    if (!gdm)
        return;

    if (ksys::act::hasTag(actor, ksys::act::tags::NotCountDefeatedNum))
        return;

    sead::SafeString name = actor->getName();
    ksys::act::getSameGroupActorName(&name, actor);
    sead::FormatFixedSafeString<128> flag("Defeated_%s_Num", name.cstr());

    s32 count = 0;
    if (gdm->getParam().get().getS32(&count, flag) && count < 10)
        gdm->incrementS32(1, flag);
}

void setNecklaceFlag(ksys::act::Actor* actor, s32 idx) {
    if (!actor)
        return;

    auto* gdm = ksys::gdt::Manager::instance();
    if (!gdm)
        return;

    auto* object = actor->getMapObject();
    if (!object)
        return;

    const sead::SafeString& map_name = gdm->getMapName();
    if (map_name.include("AocField"))
        return;

    const u32 hash_id = object->getHashId();
    sead::FormatFixedSafeString<128> flag("%s_Necklace_%d_%s_%u", map_name.cstr(), idx,
                                          actor->getName().cstr(), hash_id);
    if (isHardModeEnabled())
        flag.format("%s_Necklace_%d_%s_%u", map_name.cstr(), idx, object->getUnitConfigName(),
                    hash_id);
    gdm->setBool(true, flag);
}

bool checkNecklaceFlag(ksys::act::Actor* actor, s32 idx) {
    auto* gdm = ksys::gdt::Manager::instance();
    if (!actor || !gdm)
        return false;

    auto* object = actor->getMapObject();
    if (!object)
        return false;

    const sead::SafeString& map_name = gdm->getMapName();
    const u32 hash_id = object->getHashId();
    sead::FormatFixedSafeString<128> flag("%s_Necklace_%d_%s_%u", map_name.cstr(), idx,
                                          actor->getName().cstr(), hash_id);
    if (isHardModeEnabled())
        flag.format("%s_Necklace_%d_%s_%u", map_name.cstr(), idx, object->getUnitConfigName(),
                    hash_id);

    bool value = false;
    gdm->getParam().get().getBool(&value, flag, false);
    return value;
}

void setOreDropFlag(ksys::act::Actor* actor, s32 idx) {
    if (!actor)
        return;

    auto* gdm = ksys::gdt::Manager::instance();
    if (!gdm)
        return;

    auto* object = actor->getMapObject();
    if (!object)
        return;

    const sead::SafeString& map_name = gdm->getMapName();
    const u32 hash_id = object->getHashId();
    sead::FormatFixedSafeString<128> flag("%s_OreDrop%d_%s_%u", map_name.cstr(), idx,
                                          actor->getName().cstr(), hash_id);
    if (isHardModeEnabled())
        flag.format("%s_OreDrop%d_%s_%u", map_name.cstr(), idx, object->getUnitConfigName(),
                    hash_id);
    gdm->setBool(true, flag);
}

bool checkOreDropFlag(ksys::act::Actor* actor, s32 idx) {
    auto* gdm = ksys::gdt::Manager::instance();
    if (!actor || !gdm)
        return false;

    auto* object = actor->getMapObject();
    if (!object)
        return false;

    const sead::SafeString& map_name = gdm->getMapName();
    const u32 hash_id = object->getHashId();
    sead::FormatFixedSafeString<128> flag("%s_OreDrop%d_%s_%u", map_name.cstr(), idx,
                                          actor->getName().cstr(), hash_id);
    if (isHardModeEnabled())
        flag.format("%s_OreDrop%d_%s_%u", map_name.cstr(), idx, object->getUnitConfigName(),
                    hash_id);

    bool value = false;
    gdm->getParam().get().getBool(&value, flag, false);
    return value;
}

void setWeaponDropFlag(ksys::act::Actor* actor) {
    if (!actor)
        return;

    auto* gdm = ksys::gdt::Manager::instance();
    if (!gdm)
        return;

    auto* object = actor->getMapObject();
    if (!object)
        return;

    const sead::SafeString& map_name = gdm->getMapName();
    if (map_name.include("AocField"))
        return;

    const u32 hash_id = object->getHashId();
    sead::FormatFixedSafeString<128> flag("%s_WeaponDrop_%u", map_name.cstr(), hash_id);
    gdm->setBool(true, flag);
}

bool checkWeaponDropFlag(ksys::act::Actor* actor) {
    return checkWeaponDropFlag(actor->getMapObject());
}

bool checkWeaponDropFlag(const ksys::map::Object* object) {
    if (!object)
        return false;

    auto* gdm = ksys::gdt::Manager::instance();
    if (!gdm)
        return false;

    const u32 hash_id = object->getHashId();
    sead::FormatFixedSafeString<128> flag("%s_WeaponDrop_%u", gdm->getMapName().cstr(), hash_id);

    bool dropped = false;
    gdm->getParam().get().getBool(&dropped, flag, false);
    return dropped;
}

void setPartsDropFlag(ksys::act::Actor* actor, s32 idx) {
    if (!actor)
        return;

    auto* gdm = ksys::gdt::Manager::instance();
    if (!gdm)
        return;

    auto* object = actor->getMapObject();
    if (!object)
        return;

    const sead::SafeString& map_name = gdm->getMapName();
    const u32 hash_id = object->getHashId();
    sead::FormatFixedSafeString<128> flag("%s_PartsDrop_%u", map_name.cstr(), hash_id);

    s32 value = 0;
    if (gdm->getParam().get().getS32(&value, flag, false)) {
        sead::BitFlag8 parts(value);
        parts.setBit(idx);
        gdm->setS32(parts.getDirect(), flag);
    }
}

bool checkPartsDropFlag(ksys::act::Actor* actor, s32 idx) {
    auto* gdm = ksys::gdt::Manager::instance();
    if (!actor || !gdm)
        return false;

    auto* object = actor->getMapObject();
    if (!object)
        return false;

    const sead::SafeString& map_name = gdm->getMapName();
    const u32 hash_id = object->getHashId();
    sead::FormatFixedSafeString<128> flag("%s_PartsDrop_%u", map_name.cstr(), hash_id);

    s32 value = 0;
    gdm->getParam().get().getS32(&value, flag, false);
    if (value == 0)
        return false;

    const sead::BitFlag8 parts(value);
    return parts.isOnBit(idx);
}

bool isHitImpactForceDamageTypeMaybe(s32 damage_type) {
    switch (damage_type) {
    case 15:
    case 17:
    case 21:
    case 22:
    case 23:
    case 27:
    case 30:
    case 31:
    case 34:
        return true;
    default:
        return false;
    }
}

bool isGuardDamageType11To13Maybe(s32 damage_type) {
    switch (damage_type) {
    case 11:
    case 12:
    case 13:
        return true;
    default:
        return false;
    }
}

bool isGuardDamageType9_10_14Maybe(s32 damage_type) {
    return damage_type == 9 || damage_type == 10 || damage_type == 14;
}

bool isMasterSword(ksys::act::BaseProcLink* link) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    return accessor.getName() == "Weapon_Sword_070";
}

static bool isSilentKillable(const ksys::act::ActorLinkConstDataAccess& attacker,
                             const ksys::act::ActorLinkConstDataAccess& target) {
    if (!target.hasTag(ksys::act::tags::AcceptSilentKill))
        return false;

    ksys::act::ActorLinkConstDataAccess enemy;
    enemy.acquireActor(target);
    return !enemy.sub_7100D10FB8() && Enemy::testEnemyFlagsMaybe(enemy, 0x100);
}

bool isSilentKillable(ksys::act::Actor* attacker,
                      const ksys::act::ActorLinkConstDataAccess& target) {
    const ksys::act::ActorLinkConstDataAccess accessor{attacker};
    return isSilentKillable(accessor, target);
}

bool isSilentKillable(const ksys::act::ActorLinkConstDataAccess& attacker,
                      ksys::act::Actor* target) {
    const ksys::act::ActorLinkConstDataAccess accessor{target};
    return isSilentKillable(attacker, accessor);
}

bool isSilentKillable(ksys::act::BaseProcLink* attacker, ksys::act::Actor* target) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(attacker, &accessor);
    return isSilentKillable(accessor, target);
}

s32 getEnemyPower(ksys::act::Actor* actor) {
    if (ksys::act::isEnemyProfile(actor))
        return getGParamList(actor)->getEnemy()->mPower.ref();
    if (ksys::act::isPlayerProfile(actor))
        return 0;
    return 0;
}

bool isExplosivesEnemyAI(ksys::act::BaseProcLink* link) {
    return ksys::act::hasTag(link, ksys::act::tags::ExplosivesEnemyAI);
}

bool isExplosive(ksys::act::BaseProcLink* link) {
    return ksys::act::hasTag(link, ksys::act::tags::Explosive);
}

bool isPlayingOneHitObliteratorQuest() {
    return ksys::gdt::getFlag_BalladOfHeroes_Step02() &&
           !ksys::gdt::getFlag_BalladOfHeroes_Step03();
}

bool isOneHitObliterator(ksys::act::Actor* actor, bool check_active) {
    if (!actor)
        return false;

    ksys::act::BaseProcLink link;
    link.acquire(actor, false);
    return isOneHitObliterator(&link, check_active);
}

bool isOneHitObliterator(ksys::act::BaseProcLink* link, bool check_active) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    return isOneHitObliterator(accessor, check_active);
}

bool isOneHitObliterator(const ksys::act::ActorLinkConstDataAccess& accessor, bool check_active) {
    if (!isOneHitObliteratorActorName(accessor.getName()))
        return false;
    return !check_active || isOneHitObliteratorActive(accessor);
}

bool isOneHitObliteratorActorName(const sead::SafeString& name) {
    return !name.isEmpty() && name == "Weapon_Sword_502";
}

bool isOneHitObliteratorActive(const ksys::act::ActorLinkConstDataAccess& accessor) {
    if (accessor.isWeaponProfile()) {
        ksys::act::ActorLinkConstDataAccess weapon;
        weapon.acquireActor(accessor);
        if (isPlayingOneHitObliteratorQuest() &&
            (ksys::StageInfo::sIsCDungeon || !query::checkDeadlyQuestEscapeTiming(false))) {
            return Weapon::hasChemicalEnergyForUseMaybe(weapon);
        }
    }
    return false;
}

bool isSameAnimalTypeWolfOrBear(ksys::act::Actor* actor, ksys::act::BaseProcLink* other) {
    if (ksys::act::hasTag(actor, ksys::act::tags::AnimalTypeWolf) &&
        ksys::act::hasTag(other, ksys::act::tags::AnimalTypeWolf)) {
        return true;
    }
    if (ksys::act::hasTag(actor, ksys::act::tags::AnimalTypeBear) &&
        ksys::act::hasTag(other, ksys::act::tags::AnimalTypeBear)) {
        return true;
    }
    return false;
}

bool isKokko(ksys::act::BaseProcLink* link) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    return accessor.hasTag(ksys::act::tags::TypeKokko) || accessor.getName() == "Kokko_Simple";
}

sead::Vector3f getPreviousPos(ksys::act::BaseProcLink* link) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    return accessor.getPreviousPos();
}

bool isLargeHitImpactDamageTypeMaybe(s32 damage_type) {
    return damage_type == 21 || isBlownOffDamageTypeMaybe(damage_type);
}

bool isBlownOffDamageTypeMaybe(s32 damage_type) {
    switch (damage_type) {
    case 20:
    case 22:
    case 23:
    case 27:
    case 30:
    case 31:
        return true;
    default:
        return false;
    }
}

bool isDamageType6To8(s32 damage_type) {
    return damage_type == 6 || damage_type == 7 || damage_type == 8;
}

bool isFallDamageTypeMaybe(s32 damage_type) {
    switch (damage_type) {
    case 25:
    case 26:
        return true;
    default:
        return false;
    }
}

bool getAttackTypeName(const sead::BitFlag32& attack_type, sead::SafeString* name) {
    if (attack_type.isOnBit(0)) {
        *name = "Sword";
        return true;
    }
    if (attack_type.isOnBit(1)) {
        *name = "LargeSword";
        return true;
    }
    if (attack_type.isOnBit(2)) {
        *name = "Spear";
        return true;
    }
    if (attack_type.isOnBit(3)) {
        *name = "Arrow";
        return true;
    }
    if (attack_type.isOnBit(4)) {
        *name = "Bomb";
        return true;
    }
    if (attack_type.isOnBit(13)) {
        *name = "Body";
        return true;
    }
    if (attack_type.isOnBit(5)) {
        *name = "MagneGlove";
        return true;
    }
    if (attack_type.isOnBit(12)) {
        *name = "Ancient";
        return true;
    }
    if (attack_type.isOnBit(15)) {
        *name = "ShockWave";
        return true;
    }
    if (attack_type.isOnBit(16)) {
        *name = "GanonBeam";
        return true;
    }
    return false;
}

bool isDamageManagerField54_1_2_5(ksys::act::Actor* actor) {
    auto* damage_mgr = actor->getDamageMgr();
    if (!damage_mgr)
        return false;
    return damage_mgr->getField54() == 2 || damage_mgr->getField54() == 1 ||
           damage_mgr->getField54() == 5;
}

bool getAttackTypeName(const SensorAttackInfo* info, sead::SafeString* name) {
    if (!info)
        return false;
    const sead::BitFlag32 type = info->type;
    return getAttackTypeName(type, name);
}

bool getImpactSizeName(const SensorAttackInfo* info, sead::SafeString* name) {
    if (!info)
        return false;

    if (info->attr.isOnBit(29))
        *name = "SuperBlow";
    else if (info->attr.isOnBit(2))
        *name = "Huge";
    else if (info->attr.isOnBit(1))
        *name = "Large";
    else if (info->attr.isOnBit(0))
        *name = "Middle";
    else
        *name = "Small";
    return true;
}

bool getImpactSizeName(const sead::BitFlag32& impact_flags, sead::SafeString* name) {
    if (impact_flags.isOnBit(29))
        *name = "SuperBlow";
    else if (impact_flags.isOnBit(2))
        *name = "Huge";
    else if (impact_flags.isOnBit(1))
        *name = "Large";
    else if (impact_flags.isOnBit(0))
        *name = "Middle";
    else
        *name = "Small";
    return true;
}

ksys::act::DamageCause getDamageCause(ksys::act::Actor* actor) {
    auto* damage_mgr = actor->getDamageMgr();
    if (!damage_mgr)
        return {};
    return damage_mgr->getCause();
}

f32 getAttackSpHitDamageRatio(ksys::act::Actor* actor, ksys::act::BaseProcLink* attacker) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(attacker, &accessor);
    return actor->getParam()->getRes().mDamageParam->mSpAffectRatio.ref() *
           accessor.getAttackSpHitRatio();
}

s32 getAttackSpHitDamage(ksys::act::Actor* actor) {
    return actor->getParam()->getRes().mDamageParam->mSpAffectDamage.ref();
}

void setLinearVelocityPerFrame(ksys::phys::CharacterController* controller,
                               const sead::Vector3f& velocity) {
    ksys::act::setLinearVelocityPerFrame(controller, velocity);
}

void setAngularVelocityPerFrame(ksys::phys::CharacterController* controller,
                                const sead::Vector3f& velocity) {
    ksys::act::setAngularVelocityPerFrame(controller, velocity);
}

void setLinearVelocityPerFrame(ksys::phys::RigidBody* body, const sead::Vector3f& velocity) {
    ksys::act::setLinearVelocityPerFrame(body, velocity);
}

void setAngularVelocityPerFrame(ksys::phys::RigidBody* body, const sead::Vector3f& velocity) {
    ksys::act::setAngularVelocityPerFrame(body, velocity);
}

ksys::phys::SystemGroupHandler* getActorGroupHandler(ksys::act::BaseProcLink* link,
                                                     ksys::phys::ContactLayerType type) {
    if (!link->hasProc())
        return nullptr;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    return accessor.getGroupHandler(type);
}

ksys::phys::SystemGroupHandler*
getActorGroupHandler(const ksys::act::ActorLinkConstDataAccess& accessor,
                     ksys::phys::ContactLayerType type) {
    return accessor.getGroupHandler(type);
}

void copyEntityGroupHandler(ksys::act::Actor* actor, ksys::act::Actor* other) {
    if (!other || !other->getPhysics())
        return;

    auto* handler = other->getPhysics()->getGroupHandler(ksys::phys::ContactLayerType::Entity);
    auto* physics = actor->getPhysics();
    if (handler && physics)
        physics->setGroupHandler(handler);
}

void copyEntityGroupHandler(ksys::act::Actor* actor, ksys::act::BaseProcLink* other) {
    auto* handler = getActorGroupHandler(other, ksys::phys::ContactLayerType::Entity);
    if (handler && actor->getPhysics())
        actor->getPhysics()->setGroupHandler(handler);
}

void copySensorGroupHandler(ksys::act::Actor* actor, ksys::act::Actor* other) {
    if (!other || !other->getPhysics())
        return;

    auto* handler = other->getPhysics()->getGroupHandler(ksys::phys::ContactLayerType::Sensor);
    auto* physics = actor->getPhysics();
    if (handler && physics)
        physics->setGroupHandler(handler);
}

void copySensorGroupHandler(ksys::act::Actor* actor, ksys::act::BaseProcLink* other) {
    auto* handler = getActorGroupHandler(other, ksys::phys::ContactLayerType::Sensor);
    if (handler && actor->getPhysics())
        actor->getPhysics()->setGroupHandler(handler);
}

void restoreEntityGroupHandler(ksys::act::Actor* actor) {
    if (auto* physics = actor->getPhysics())
        physics->setGroupHandler(physics->getOwnGroupHandler(ksys::phys::ContactLayerType::Entity));
}

void restoreSensorGroupHandler(ksys::act::Actor* actor) {
    if (auto* physics = actor->getPhysics())
        physics->setGroupHandler(physics->getOwnGroupHandler(ksys::phys::ContactLayerType::Sensor));
}

void markChemicalForRemoval(ksys::act::Chemical* chemical) {
    if (chemical)
        chemical->requestRemoveFromWorld();
}

void ensureFreeMovingState(ksys::phys::CharacterController* controller) {
    if (!controller)
        return;
    const ksys::phys::CharacterState state = ksys::phys::CharacterState::Climbing;
    if (s32(controller->getState()) != s32(state))
        controller->sub_7100F5F458(state);
}

void ensureJumpingState(ksys::phys::CharacterController* controller) {
    if (!controller)
        return;
    const ksys::phys::CharacterState state = ksys::phys::CharacterState::Jumping;
    if (s32(controller->getState()) != s32(state))
        controller->sub_7100F5F458(state);
}

void ensureFreeMovingState(ksys::act::Actor* actor) {
    auto* controller = actor ? actor->getCharacterController() : nullptr;
    ensureFreeMovingState(controller);
}

void ensureJumpingState(ksys::act::Actor* actor) {
    auto* controller = actor ? actor->getCharacterController() : nullptr;
    ensureJumpingState(controller);
}

bool isInFreeMovingState(const ksys::phys::CharacterController* controller) {
    return controller && controller->getState() == ksys::phys::CharacterState::Climbing;
}

bool isOnGround(const ksys::phys::CharacterController* controller) {
    return controller && controller->getState() == ksys::phys::CharacterState::OnGround;
}

bool isInFreeMovingState(ksys::act::Actor* actor) {
    return actor && isInFreeMovingState(actor->getCharacterController());
}

}  // namespace uking::act
