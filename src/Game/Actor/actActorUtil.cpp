#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectBow.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectEnemyRace.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGiantArmorSlot.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectLargeSword.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectNpcEquipment.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectShield.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectSmallSword.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectSpear.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Terrain/teraSystem.h"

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
    return sead::DynamicCast<DamageManagerBase>(actor->getDamageMgr());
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

void removeMtx34Scale(sead::Matrix34f* out, const sead::Matrix34f& mtx) {
    for (s32 i = 0; i < 3; ++i) {
        sead::Vector3f base;
        mtx.getBase(base, i);
        base.normalize();
        out->setBase(i, base);
    }
    out->setTranslation(mtx.getTranslation());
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

bool isHorizontalDirWithinAngle(const sead::Vector3f& to, const sead::Vector3f& from,
                                const sead::Vector3f& dir, f32 angle) {
    sead::Vector3f diff = to;
    diff -= from;
    diff.y = 0.0f;
    diff.normalize();
    return diff.dot(dir) >= sead::Mathf::cos(angle);
}

}  // namespace uking::act
