#include "KingSystem/ActorSystem/actActorUtil.h"
#include <container/seadSafeArray.h>
#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>
#include "Game/Actor/actArmorDefinitions.h"
#include "KingSystem/ActorSystem/Attention/actActorAttention.h"
#include "KingSystem/ActorSystem/Attention/actAttClient.h"
#include "KingSystem/ActorSystem/Profiles/actRopeBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/ActorSystem/actPlayerArmors.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Ecosystem/ecoSystem.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Map/mapDebug.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physSystem.h"
#include "KingSystem/Resource/Actor/resResourceActorLink.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectNpc.h"
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "KingSystem/World/worldManager.h"

namespace ksys::act {

namespace {

ActorLinkConstDataAccess getAccessor(BaseProcLink* link) {
    ActorLinkConstDataAccess accessor;
    acquireActor(link, &accessor);
    return accessor;
}

ActorLinkConstDataAccess getAccessor(Actor* actor) {
    ActorLinkConstDataAccess accessor{actor};
    return accessor;
}

sead::SafeString sDefaultDropActor = "Item_Fruit_A";
sead::SafeArray<const char*, 6> sArrowTypes{{
    "NormalArrow",
    "BombArrow_A",
    "AncientArrow",
    "FireArrow",
    "IceArrow",
    "ElectricArrow",
}};
gdt::FlagHandle sAnimalMasterAppearanceHandle = gdt::InvalidHandle;
gdt::FlagHandle sFairyCountCheckHandle = gdt::InvalidHandle;
gdt::FlagHandle sIsGetStopTimerLv2Handle = gdt::InvalidHandle;

}  // namespace

bool hasTag(Actor* actor, const sead::SafeString& tag) {
    if (!actor)
        return false;
    return actor->getParam()->getRes().mActorLink->hasTag(tag.cstr());
}

bool hasTag(BaseProcLink* link, const sead::SafeString& tag) {
    return hasTag(getAccessor(link), tag);
}

bool hasTag(const ActorLinkConstDataAccess& accessor, const sead::SafeString& tag) {
    return accessor.hasTag(tag.cstr());
}

bool hasTag(const sead::SafeString& actor, const sead::SafeString& tag) {
    auto* data = InfoData::instance();
    return data && data->hasTag(actor.cstr(), tag.cstr());
}

bool hasTag(Actor* actor, u32 tag) {
    return actor && actor->getParam()->getRes().mActorLink->hasTag(tag);
}

bool hasTag(BaseProcLink* link, u32 tag) {
    return hasTag(getAccessor(link), tag);
}

bool hasTag(const ActorLinkConstDataAccess& accessor, u32 tag) {
    return accessor.hasTag(tag);
}

bool hasTag(const sead::SafeString& actor, u32 tag) {
    auto* data = InfoData::instance();
    return data && data->hasTag(actor.cstr(), tag);
}

bool hasOneTagAtLeast(Actor* actor, const sead::SafeString& tags) {
    sead::FixedSafeString<32> tag;
    for (auto it = tags.tokenBegin(","); tags.tokenEnd(",") != it; ++it) {
        it.get(&tag);
        if (hasTag(actor, tag))
            return true;
    }
    return false;
}

bool hasOneTagAtLeast(BaseProcLink* link, const sead::SafeString& tags) {
    sead::FixedSafeString<32> tag;
    for (auto it = tags.tokenBegin(","); tags.tokenEnd(",") != it; ++it) {
        it.get(&tag);
        if (hasTag(link, tag))
            return true;
    }
    return false;
}

bool hasOneTagAtLeast(const ActorLinkConstDataAccess& accessor, const sead::SafeString& tags) {
    sead::FixedSafeString<32> tag;
    for (auto it = tags.tokenBegin(","); tags.tokenEnd(",") != it; ++it) {
        it.get(&tag);
        if (hasTag(accessor, tag))
            return true;
    }
    return false;
}

// NON_MATCHING: this version doesn't have unnecessary register moves.
bool shouldSkipSpawnWhenRaining(map::Object* obj) {
    if (obj->getFlags().isOff(map::Object::Flag::CreateNotRain))
        return false;

    if (!world::Manager::instance())
        return false;

    const auto pos = obj->getTranslate();
    return !world::Manager::instance()->isRaining(pos);
}

bool shouldSkipSpawnIfGodForestOff(map::Object* obj) {
    bool value = false;
    if (obj->getFlags().isOff(map::Object::Flag::UnderGodForestOff))
        return false;
    if (!gdt::Manager::instance()->getBool(sAnimalMasterAppearanceHandle, &value, true))
        return false;
    return value != 0;
}

bool shouldSkipSpawnGodForestActor(map::Object* obj) {
    bool value = false;
    if (obj->getFlags().isOn(map::Object::Flag::UnderGodForest) &&
        gdt::Manager::instance()->getBool(sAnimalMasterAppearanceHandle, &value, true) && !value) {
        return true;
    }
    return shouldSkipSpawnIfGodForestOff(obj);
}

static bool isFairyCountCheckEnabled() {
    bool value = false;
    return gdt::Manager::instance()->getBool(sFairyCountCheckHandle, &value, true) && value;
}

bool shouldSkipSpawnFairy(map::Object* obj) {
    const map::ActorData& actor_data = obj->getActorData();
    if (!actor_data.mFlags.isOnBit(map::ActorData::Flag::Fairy))
        return false;

    return isFairyCountCheckEnabled();
}

bool shouldSkipSpawnFairy(const sead::SafeString& actor) {
    auto* info = InfoData::instance();
    if (!info || !info->hasTag(actor.cstr(), tags::Fairy))
        return false;

    return isFairyCountCheckEnabled();
}

void initSpawnConditionGameDataFlags() {
    sFairyCountCheckHandle = gdt::Manager::instance()->getBoolHandle("FairyCountCheck");
    sAnimalMasterAppearanceHandle =
        gdt::Manager::instance()->getBoolHandle("AnimalMaster_Appearance");
    sIsGetStopTimerLv2Handle = gdt::Manager::instance()->getBoolHandle("IsGet_Obj_StopTimerLv2");
}

// TODO: remove this once IsGetStopTimerLv2 is used
// The only purpose of this function is to prevent sIsGetStopTimerLv2Handle from being optimized out
auto initSpawnConditionGameDataFlags_dummy() {
    return sIsGetStopTimerLv2Handle;
}

// NON_MATCHING: redundant branches in the original code.
bool hasAnyRevivalTag(const sead::SafeString& actor) {
    auto* info = InfoData::instance();
    al::ByamlIter iter;
    if (!info || !info->getActorIter(&iter, actor.cstr()))
        return false;

    for (auto tag : {
             tags::RevivalBloodyMoon,
             tags::RevivalRandom,
             tags::RevivalNone,
             tags::RevivalNoneForUsed,
             tags::RevivalRandomForDrop,
             tags::RevivalNoneForDrop,
             tags::RevivalUnderGodTime,
         }) {
        if (info->hasTag(iter, tag))
            return true;
    }
    return false;
}

bool hasStopTimerMiddleTag(Actor* actor) {
    return hasTag(actor, tags::StopTimerMiddle);
}

bool hasStopTimerShortTag(Actor* actor) {
    return hasTag(actor, tags::StopTimerShort);
}

// NON_MATCHING: ???
const char* arrowTypeToString(ArrowType idx) {
    return sArrowTypes[u32(idx)];
}

ArrowType arrowTypeFromString(const sead::SafeString& name) {
    for (s32 i = 0; i < sArrowTypes.size(); ++i) {
        if (name == sArrowTypes[i])
            return ArrowType(i);
    }
    return ArrowType::Invalid;
}

ZukanType getZukanType(al::ByamlIter* iter) {
    if (!iter)
        return ZukanType::Invalid;

    auto* info = InfoData::instance();

    if (info->hasTag(*iter, tags::ZukanAnimal))
        return ZukanType::Animal;

    if (info->hasTag(*iter, tags::ZukanEnemy))
        return ZukanType::Enemy;

    if (info->hasTag(*iter, tags::ZukanSozai))
        return ZukanType::Sozai;

    if (info->hasTag(*iter, tags::ZukanWeapon))
        return ZukanType::Weapon;

    if (info->hasTag(*iter, tags::ZukanOther))
        return ZukanType::Other;

    return ZukanType::Invalid;
}

ZukanType getZukanType(Actor* actor) {
    if (!actor)
        return ZukanType::Invalid;

    if (hasTag(actor, tags::ZukanAnimal))
        return ZukanType::Animal;

    if (hasTag(actor, tags::ZukanEnemy))
        return ZukanType::Enemy;

    if (hasTag(actor, tags::ZukanSozai))
        return ZukanType::Sozai;

    if (hasTag(actor, tags::ZukanWeapon))
        return ZukanType::Weapon;

    if (hasTag(actor, tags::ZukanOther))
        return ZukanType::Other;

    return ZukanType::Invalid;
}

static bool isProfile(const ActorLinkConstDataAccess& accessor, const sead::SafeString& profile) {
    return accessor.hasProc() && accessor.getProfile() == profile;
}

bool isPlayerProfile(const ActorLinkConstDataAccess& accessor) {
    return isProfile(accessor, "Player");
}

bool isPlayerProfile(Actor* actor) {
    return isPlayerProfile(getAccessor(actor));
}

bool isPlayerProfile(BaseProcLink* link) {
    return isPlayerProfile(getAccessor(link));
}

const sead::SafeString& getDefaultDropActor() {
    return sDefaultDropActor;
}

bool isCameraProfile(Actor* actor) {
    return isProfile(getAccessor(actor), "Camera");
}

bool isNPCProfile(const ActorLinkConstDataAccess& accessor) {
    return isProfile(accessor, "NPC");
}

bool isNPCProfile(Actor* actor) {
    return isNPCProfile(getAccessor(actor));
}

bool isNPCProfile(BaseProcLink* link) {
    return isNPCProfile(getAccessor(link));
}

bool isNPCOffPodFromWeapon(Actor* actor) {
    if (!actor)
        return false;

    auto* gparam = actor->getParam()->getRes().mGParamList;
    if (!gparam)
        return false;

    const auto* npc_param = gparam->getNpc();
    return npc_param && npc_param->mIsOffPodFromWeapon.ref();
}

bool isDemoNPCProfile(Actor* actor) {
    return isProfile(getAccessor(actor), "DemoNPC");
}

bool isEnemyProfile(const ActorLinkConstDataAccess& accessor) {
    if (!accessor.hasProc())
        return false;

    const auto& profile = accessor.getProfile();

    return profile == "Enemy" || profile == "GiantEnemy" || profile == "Guardian" ||
           profile == "GuardianComponent" || profile == "LastBoss" || profile == "GelEnemy" ||
           profile == "EnemySwarm" || profile == "SiteBoss" || profile == "Sandworm" ||
           profile == "Dragon";
}

bool isEnemyProfile(Actor* actor) {
    return isEnemyProfile(getAccessor(actor));
}

bool isEnemyProfile(BaseProcLink* link) {
    return isEnemyProfile(getAccessor(link));
}

bool isGuardianProfile(BaseProcLink* link) {
    const auto accessor = getAccessor(link);
    if (!accessor.hasProc())
        return false;

    const auto& profile = accessor.getProfile();
    return profile == "Guardian" || profile == "GuardianComponent";
}

bool isLargeEnemy(const ActorLinkConstDataAccess& accessor) {
    if (!accessor.hasProc())
        return false;

    const auto& profile = accessor.getProfile();
    return profile == "GiantEnemy" || profile == "LastBoss" || profile == "SiteBoss" ||
           profile == "Sandworm" || profile == "Dragon";
}

bool isLargeEnemy(Actor* actor) {
    return isLargeEnemy(getAccessor(actor));
}

bool isGanonBeast(const ActorLinkConstDataAccess& accessor) {
    return accessor.hasProc() && accessor.getName() == "Enemy_GanonBeast";
}

bool isGanonBeast(BaseProcLink* link) {
    return isGanonBeast(getAccessor(link));
}

bool isNotLivingCreature(Actor* actor) {
    return isNotLivingCreature(getAccessor(actor));
}

bool isNotLivingCreature(const ActorLinkConstDataAccess& accessor) {
    if (isPlayerProfile(accessor))
        return false;
    if (isNPCProfile(accessor))
        return false;
    if (isEnemyProfile(accessor))
        return false;
    if (isHorseProfile(accessor))
        return false;
    if (isPreyOrSwarm(accessor))
        return false;
    return true;
}

bool isNotLivingCreature(BaseProcLink* link) {
    return isNotLivingCreature(getAccessor(link));
}

bool isWeaponProfile(const ActorLinkConstDataAccess& accessor) {
    if (!accessor.hasProc())
        return false;
    return isWeaponProfile(accessor.getName());
}

bool isWeaponProfile(const sead::SafeString& actor) {
    const char* profile = nullptr;
    InfoData::instance()->getActorProfile(&profile, actor.cstr());
    return sead::SafeString(profile).startsWith("Weapon");
}

bool isWeaponProfile(Actor* actor) {
    return isWeaponProfile(getAccessor(actor));
}

bool isWeaponProfile(BaseProcLink* link) {
    return isWeaponProfile(getAccessor(link));
}

bool isWeaponOrArmor(const ActorLinkConstDataAccess& accessor) {
    if (!accessor.hasProc())
        return false;

    const auto& name = accessor.getName();
    const char* profile_cstr = nullptr;
    InfoData::instance()->getActorProfile(&profile_cstr, name.cstr());

    const sead::SafeString profile = profile_cstr;
    return profile.startsWith("Weapon") || profile.startsWith("OptionalWeapon") ||
           profile.startsWith("Armor");
}

bool isWeaponOrArmor(Actor* actor) {
    return isWeaponOrArmor(getAccessor(actor));
}

bool isBulletProfile(const ActorLinkConstDataAccess& accessor) {
    return isProfile(accessor, "Bullet");
}

bool isBulletProfile(Actor* actor) {
    return isBulletProfile(getAccessor(actor));
}

bool isBulletProfile(BaseProcLink* link) {
    return isBulletProfile(getAccessor(link));
}

bool isHorseProfile(const ActorLinkConstDataAccess& accessor) {
    return isProfile(accessor, "Horse");
}

bool isHorseProfile(Actor* actor) {
    return isHorseProfile(getAccessor(actor));
}

bool isHorseProfile(BaseProcLink* link) {
    return isHorseProfile(getAccessor(link));
}

bool isAttClientEnabled(Actor* actor, const sead::SafeString& client) {
    if (!actor || !actor->getAttention())
        return false;
    return actor->getAttention()->isClientEnabled(client);
}

bool isGrabAttClientEnabled(void*, BaseProcLink* link) {
    return getAccessor(link).isAttClientEnabled("Grab");
}

bool isStalfosParts(BaseProcLink* link) {
    const auto accessor = getAccessor(link);
    return accessor.hasProc() && accessor.hasTag(tags::StalfosParts);
}

bool isDoor(const ActorLinkConstDataAccess& accessor) {
    return accessor.hasProc() && accessor.hasTag(tags::Door);
}

bool isDoor(BaseProcLink* link) {
    return isDoor(getAccessor(link));
}

bool isPreyOrSwarm(const ActorLinkConstDataAccess& accessor) {
    if (!accessor.hasProc())
        return false;
    const auto& profile = accessor.getProfile();
    return profile == "Prey" || profile == "Swarm";
}

bool isPreyOrSwarm(Actor* actor) {
    return isPreyOrSwarm(getAccessor(actor));
}

bool isPreyOrSwarm(BaseProcLink* link) {
    return isPreyOrSwarm(getAccessor(link));
}

bool isWolfOrBear(const ActorLinkConstDataAccess& accessor) {
    if (!accessor.hasProc())
        return false;
    return accessor.hasTag(tags::AnimalTypeWolf) || accessor.hasTag(tags::AnimalTypeBear);
}

bool isWolfOrBear(Actor* actor) {
    return isWolfOrBear(getAccessor(actor));
}

bool isWolfOrBear(BaseProcLink* link) {
    return isWolfOrBear(getAccessor(link));
}

bool isRope(Actor* actor) {
    const auto accessor = getAccessor(actor);
    return accessor.hasProc() && accessor.isDerivedFrom<RopeBase>();
}

bool isRope(BaseProcLink* link) {
    const auto accessor = getAccessor(link);
    return accessor.hasProc() && accessor.isDerivedFrom<RopeBase>();
}

bool isTreeOrScaffoldOrSignboard(Actor* actor) {
    const auto accessor = getAccessor(actor);
    if (!accessor.hasProc())
        return false;

    return accessor.hasTag(tags::Tree) || accessor.hasTag(tags::Scaffold) ||
           accessor.hasTag(tags::Signboard);
}

bool isAirOctaPlatform(const sead::SafeString& name) {
    return name == "Obj_BoardWood_Square_01" || name == "Obj_BoardWood_Triangle_01" ||
           name == "FldObj_DLC_FlyShield_A_Snow_01" || name == "FldObj_DLC_FlyShield_A_Snow_02";
}

bool isAirOctaWoodPlatformDlc(const sead::SafeString& name) {
    return name == "FldObj_DLC_FlyShield_Wood_A_02" ||
           name == "FldObj_DLC_FlyShield_Wood_A_Snow_02";
}

void getRevivalGridPosition(const sead::Vector3f& pos, int* col1, int* row1, int* col2, int* row2) {
    const int col = sead::Mathi::clamp((int(pos.x) + 5000) / 1000, 0, 9);
    const int row = sead::Mathi::clamp((int(pos.z) + 4000) / 1000, 0, 7);

    const auto x = (float(col) + 0.5f) * 1000.0f - 5000.0f;
    const auto z = (float(row) + 0.5f) * 1000.0f - 4000.0f;

    if (x < pos.x) {
        *col1 = col;
        *col2 = col + 1;
    } else {
        *col1 = col - 1;
        *col2 = col;
    }

    if (z < pos.z) {
        *row1 = row;
        *row2 = row + 1;
    } else {
        *row1 = row - 1;
        *row2 = row;
    }
}

bool enableAttClient(Actor* actor, const sead::SafeString& client) {
    if (!actor || !actor->getAttention())
        return false;
    return actor->getAttention()->enableClient(client);
}

bool disableAttClient(Actor* actor, const sead::SafeString& client) {
    if (!actor || !actor->getAttention())
        return false;
    return actor->getAttention()->disableClient(client);
}

void enableAllAttClients(Actor* actor) {
    if (actor && actor->getAttention())
        actor->getAttention()->enableAllClients();
}

void disableAllAttClients(Actor* actor) {
    if (actor && actor->getAttention())
        actor->getAttention()->disableAllClients();
}

AttClient* getAttClientByName(Actor* actor, const sead::SafeString& client) {
    if (!actor || !actor->getAttention())
        return nullptr;
    return actor->getAttention()->getClientByName(client);
}

const AttClient* getAttClientByName(const Actor* actor, const sead::SafeString& client) {
    if (!actor)
        return nullptr;
    const ActorAttention* attention = actor->getAttention();
    return attention ? attention->getClientByName(client) : nullptr;
}

void setEnabledTalkAndLockOn(Actor* actor, bool enabled) {
    if (!actor || !actor->getAttention())
        return;

    auto* talk = actor->getAttention()->getClientByName("Talk");
    auto* lock_on = actor->getAttention()->getClientByName("LockOn");
    if (!talk)
        return;

    talk->setEnabled(enabled);
    if (lock_on)
        lock_on->setEnabled(enabled);
}

bool getSameGroupActorName(sead::SafeString* name, BaseProcLink* link) {
    return getAccessor(link).getSameGroupActorName(name);
}

bool getSameGroupActorName(sead::SafeString* name, Actor* actor) {
    return getAccessor(actor).getSameGroupActorName(name);
}

bool getSameGroupActorName(sead::SafeString* name, const sead::SafeString& default_value,
                           al::ByamlIter* actor_info) {
    const sead::SafeString value = InfoData::instance()->getSameGroupActorName(*actor_info);
    if (value.isEmpty()) {
        *name = default_value;
        return false;
    }
    *name = value;
    return true;
}

bool getSameGroupActorName(sead::SafeString* name, const sead::SafeString& actor_name) {
    const sead::SafeString value = InfoData::instance()->getSameGroupActorName(actor_name.cstr());
    if (value.isEmpty()) {
        *name = actor_name;
        return false;
    }
    *name = value;
    return true;
}

bool getRandomAreaItem(sead::SafeString* item, const eco::AreaItemType& type,
                       const sead::Vector3f& pos) {
    auto* eco = eco::Ecosystem::instance();
    if (!eco)
        return false;

    const int area = eco->getFieldMapArea(pos.x, pos.z);
    eco::AreaItemSet items;
    eco->getAreaItems(area, type, &items);

    int chosen_idx = -1;
    int running_total = 0;

    for (int idx = 0; idx < items.count; ++idx) {
        const int num = items.items[idx].num;
        running_total += num;
        if (int(sead::GlobalRandom::instance()->getU32(running_total)) < num)
            chosen_idx = idx;
    }

    if (chosen_idx < 0) {
        *item = sead::SafeString::cEmptyString;
        return false;
    }

    *item = items.items[chosen_idx].name;
    return true;
}

bool isInSatoriMountainArea(const sead::Vector3f& pos) {
    return eco::Ecosystem::instance()->getFieldMapArea(pos.x, pos.z) == 64;
}

void findLinkedActor(BaseProcAccessor* accessor, Actor* actor, const sead::SafeString& name) {
    if (actor && actor->getMapObject() && actor->getMapObject()->getLinkData()) {
        auto* object = actor->getMapObject()->getLinkData()->findLinkedObject(name);
        if (object) {
            object->getActorWithAccessor(*accessor);
            return;
        }
    }
    accessor->acquire(nullptr);
}

void* sub_7100EE2258(map::Object* object, bool a2) {
    return nullptr;
}

void acquireSensorBlindActor(ActorLinkConstDataAccess* accessor, Actor* actor) {
    auto* object = actor->getMapObject();
    if (object && object->getLinkData()) {
        auto* link = object->getLinkData()->findLinkWithType(map::MapLinkDefType::SensorBlind);
        if (link) {
            link->getObjectProcWithAccessor(*accessor);
            return;
        }
    }
    accessor->acquire(nullptr);
}

void acquireBodyActor(ActorLinkConstDataAccess* accessor, phys::RigidBody* body) {
    if (!body || !body->getUserTag())
        return;
    if (auto* tag = sead::DynamicCast<PhysicsUserTag>(body->getUserTag()))
        tag->acquireActor(accessor);
}

bool isPlayerNonAreaSensorBody(phys::RigidBody* body) {
    if (!body->getUserTag())
        return false;
    auto* tag = sead::DynamicCast<PhysicsUserTag>(body->getUserTag());
    if (!tag)
        return false;

    ActorLinkConstDataAccess accessor;
    tag->acquireActor(&accessor);
    if (!accessor.hasProc() || !accessor.isPlayerProfile())
        return false;
    return body->getHkBodyName() != "SensorForArea";
}

s32 Actor::actorAIGetInt(const sead::SafeString& key, s32 default_) const {
    const s32* value = nullptr;
    if (mRootAi && mRootAi->getMapUnitParam(&value, key) && value)
        return *value;
    return default_;
}

s32 Actor::getFieldBodyGroupId() const {
    s32 id = -1;
    if (!mMapObjIter.tryGetParamIntByKey(&id, "FieldBodyGroup"))
        id = -1;
    return id;
}

void getPlacementNameAndUniqueName(Actor* actor, sead::BufferedSafeString* name,
                                   sead::BufferedSafeString* unique_name) {
    name->clear();
    unique_name->clear();
    if (actor)
        map::getNameAndUniqueName(actor->getMapObject(), name, unique_name);
}

static bool isArmorSeries(const sead::SafeString& name, uking::act::ArmorSeries series) {
    return name == uking::act::ArmorSeriesNames[s32(series)];
}

void getArmorSetFlags(sead::TypedBitFlag<ArmorSetBonus>* flags, const sead::SafeString& series) {
    using uking::act::ArmorSeries;

    if (isArmorSeries(series, ArmorSeries::Zora)) {
        flags->set(ArmorSetBonus::SwimDashStaminaUp);
    } else if (isArmorSeries(series, ArmorSeries::Gerudo)) {
        flags->set(ArmorSetBonus::_2);
    } else if (isArmorSeries(series, ArmorSeries::GerudoCloth)) {
        flags->set(ArmorSetBonus::ResistHot);
    } else if (isArmorSeries(series, ArmorSeries::Rito)) {
        flags->set(ArmorSetBonus::Unfreezable);
    } else if (isArmorSeries(series, ArmorSeries::Goron)) {
        flags->set(ArmorSetBonus::Fireproof);
    } else if (isArmorSeries(series, ArmorSeries::Sheikah)) {
        flags->set(ArmorSetBonus::NightSpeedUp);
    } else if (isArmorSeries(series, ArmorSeries::Stalfos)) {
        flags->set(ArmorSetBonus::BoneAttackUp);
    } else if (isArmorSeries(series, ArmorSeries::Ancient)) {
        flags->set(ArmorSetBonus::AncientProficiency);
    } else if (isArmorSeries(series, ArmorSeries::Climb)) {
        flags->set(ArmorSetBonus::ClimbJumpStaminaUp);
    } else if (isArmorSeries(series, ArmorSeries::Rubber)) {
        flags->set(ArmorSetBonus::Unshockable);
    } else if (isArmorSeries(series, ArmorSeries::Power) ||
               isArmorSeries(series, ArmorSeries::AmiiboMajorasMask)) {
        flags->set(ArmorSetBonus::ChargeAttackStaminaUp);
    } else if (isArmorSeries(series, ArmorSeries::Korok) ||
               isArmorSeries(series, ArmorSeries::AmiiboOcarinaOfTime) ||
               isArmorSeries(series, ArmorSeries::AmiiboWindWaker) ||
               isArmorSeries(series, ArmorSeries::AmiiboTwilightPrincess) ||
               isArmorSeries(series, ArmorSeries::AmiiboSkywardSword) ||
               isArmorSeries(series, ArmorSeries::AmiiboFirstHero)) {
        flags->set(ArmorSetBonus::MasterSwordBeamUp);
    } else if (isArmorSeries(series, ArmorSeries::Black) ||
               isArmorSeries(series, ArmorSeries::Tingle)) {
        flags->set(ArmorSetBonus::NightSpeedUp);
        flags->set(ArmorSetBonus::_1000);
    } else if (isArmorSeries(series, ArmorSeries::Phantom)) {
        flags->set(ArmorSetBonus::_1000);
    } else if (isArmorSeries(series, ArmorSeries::PhantomGanon)) {
        flags->set(ArmorSetBonus::BoneAttackUp);
        flags->set(ArmorSetBonus::_1000);
    } else if (isArmorSeries(series, ArmorSeries::RoyalGuard)) {
        flags->set(ArmorSetBonus::ChargeAttackStaminaUp);
        flags->set(ArmorSetBonus::SwimDashStaminaUp);
        flags->set(ArmorSetBonus::ClimbJumpStaminaUp);
    } else if (isArmorSeries(series, ArmorSeries::Collaboration)) {
        flags->set(ArmorSetBonus::SwimDashStaminaUp);
    }
}

namespace {
sead::SafeString sStr_Atk = "Atk";
sead::SafeString sStr_Tgt = "Tgt";
sead::SafeString sStr_Body = "Body";
sead::SafeString sStr_Chemical = "Chemical";
sead::SafeString sStr_EntitySensor = "EntitySensor";
sead::SafeString sStr_Secure = "Secure";
sead::SafeString sStr_Lod = "Lod";
sead::SafeString sStr_CameraCheck = "CameraCheck";
sead::SafeString sStr_GeneralSensor = "GeneralSensor";
}  // namespace

const sead::SafeString& getStr_Atk() {
    return sStr_Atk;
}

const sead::SafeString& getStr_Tgt() {
    return sStr_Tgt;
}

const sead::SafeString& getStr_Body() {
    return sStr_Body;
}

const sead::SafeString& getStr_Chemical() {
    return sStr_Chemical;
}

const sead::SafeString& getStr_EntitySensor() {
    return sStr_EntitySensor;
}

const sead::SafeString& getStr_Secure() {
    return sStr_Secure;
}

const sead::SafeString& getStr_Lod() {
    return sStr_Lod;
}

const sead::SafeString& getStr_CameraCheck() {
    return sStr_CameraCheck;
}

const sead::SafeString& getStr_GeneralSensor() {
    return sStr_GeneralSensor;
}

void addBodyGroupToWorld(Actor* actor, const sead::SafeString& group_name) {
    auto* set = actor->getRigidBody(group_name.cstr());
    if (!set)
        return;
    for (int i = 0, n = set->getRigidBodies().size(); i < n; ++i)
        set->getRigidBody(i)->addToWorld();
}

void addMainBodyToWorld(Actor* actor) {
    if (auto* controller = actor->getCharacterController()) {
        controller->addToWorld();
        return;
    }
    if (auto* body = actor->getMainBody())
        body->addToWorld();
}

void removeMainBodyFromWorld(Actor* actor) {
    if (auto* controller = actor->getCharacterController()) {
        controller->removeFromWorld();
        return;
    }
    if (auto* body = actor->getMainBody())
        body->removeFromWorld();
}

void addTgtBodiesToWorld(Actor* actor) {
    auto* set = actor->getRigidBody(getStr_Tgt().cstr());
    if (set) {
        for (int i = 0, n = set->getRigidBodies().size(); i < n; ++i)
            set->getRigidBody(i)->addToWorld();
    }
    sub_7100EE54E8(actor);
}

void removeTgtBodiesFromWorld(Actor* actor) {
    auto* set = actor->getRigidBody(getStr_Tgt().cstr());
    if (set) {
        for (int i = 0, n = set->getRigidBodies().size(); i < n; ++i)
            set->getRigidBody(i)->removeFromWorld();
    }
    sub_7100EE56C0(actor);
}

void setPhysicsPosition(Actor* actor, const sead::Vector3f& pos) {
    if (auto* controller = actor->getCharacterController()) {
        if (controller->isAddedToWorld())
            controller->changePosition(pos);
        else
            controller->setPosition(pos);
        return;
    }

    auto* body = actor->getMainBody();
    if (!body)
        return;

    if (body->isAddedToWorld())
        body->changePosition(pos, phys::KeepAngularVelocity{false});
    else
        body->setPosition(pos);
}

void setPhysicsTransform(Actor* actor, const sead::Matrix34f& mtx) {
    if (auto* controller = actor->getCharacterController()) {
        if (controller->isAddedToWorld())
            controller->changePositionAndRotation(mtx);
        else
            controller->setTransform(mtx);
        return;
    }

    auto* body = actor->getMainBody();
    if (!body)
        return;

    if (body->isAddedToWorld())
        body->changePositionAndRotation(mtx);
    else
        body->setTransform(mtx);
}

void setPhysicsLinearVelocity(Actor* actor, const sead::Vector3f& velocity) {
    if (auto* controller = actor->getCharacterController()) {
        controller->setLinearVelocity(velocity * 30.0f);
    } else if (auto* body = actor->getMainBody()) {
        body->setLinearVelocity(velocity * 30.0f);
    }
}

void setPhysicsAngularVelocity(Actor* actor, const sead::Vector3f& velocity) {
    if (auto* controller = actor->getCharacterController()) {
        controller->setAngularVelocity(velocity * 30.0f);
    } else if (auto* body = actor->getMainBody()) {
        body->setAngularVelocity(velocity * 30.0f);
    }
}

void applyPhysicsLinearImpulse(Actor* actor, const sead::Vector3f& impulse) {
    if (auto* controller = actor->getCharacterController()) {
        controller->sub_7100F60398(impulse);
        return;
    }
    if (auto* body = actor->getMainBody())
        body->applyLinearImpulse(impulse);
}

bool itemIsForSale(Actor* actor) {
    auto* object = actor->getMapObject();
    if (!object)
        return false;
    auto* links = object->getLinkData();
    return links && links->findLinkWithType(map::MapLinkDefType::ForSale) != nullptr;
}

bool hasForSaleLink(map::Object* object) {
    if (!object)
        return false;
    auto* links = object->getLinkData();
    return links && links->findLinkWithType(map::MapLinkDefType::ForSale) != nullptr;
}

void setPhysicsMtx(Actor* actor, const sead::Matrix34f& mtx) {
    if (auto* physics = actor->getPhysics())
        physics->setMtxAndScale(mtx, false, false, actor->getScale().x);
}

void setPhysicsMtxTranslation(Actor* actor, const sead::Vector3f& translation) {
    sead::Matrix34f mtx = actor->getMtx();
    mtx.setTranslation(translation);
    setPhysicsMtx(actor, mtx);
}

void getGravity(sead::Vector3f* gravity, Actor* actor) {
    if (auto* controller = actor->getCharacterController()) {
        *gravity = controller->getGravity();
        *gravity *= controller->getGravityFactor();
    } else {
        *gravity = phys::System::instance()->getGravity();
        if (auto* body = actor->getMainBody())
            *gravity *= body->getGravityFactor();
    }
}

void getGravityPerFrame(sead::Vector3f* gravity, Actor* actor) {
    getGravity(gravity, actor);
    *gravity *= 1.0f / (30.0f * 30.0f);
}

}  // namespace ksys::act
