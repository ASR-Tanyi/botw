#include "Game/Actor/actDropData.h"
#include "Game/Actor/Damage/actDamageMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actGlobalParameter.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Map/mapActorPreLoadMgr.h"
#include "KingSystem/Resource/Actor/resResourceDrop.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGlobal.h"
#include "KingSystem/System/StageInfo.h"
#include "KingSystem/World/worldManager.h"

namespace uking::act {

namespace {

const char* sTableNames[DropData::NumTables] = {
    "Normal", "Burnout", "Iced", "Electronic", "Boiled", "Happy", "Rain",
};

const char* const& getTableName(s32 type) {
    if (u32(type) < DropData::NumTables)
        return sTableNames[type];
    return sTableNames[0];
}

const ksys::res::GParamListObjectGlobal* getGlobalParam() {
    auto* global = ksys::act::GlobalParameter::instance();
    return global ? global->getGlobalParam() : nullptr;
}

void getBombDropVelocity(sead::Vector3f* velocity, f32* random) {
    auto* param = getGlobalParam();
    *random = param->mDropItemVelRandomFromBomb.ref();
    velocity->x = 0;
    velocity->y = param->mDropItemVelYFromBomb.ref();
    velocity->z = param->mDropItemVelXZFromBomb.ref();
}

void getRupeeRabbitDropVelocity(sead::Vector3f* velocity, f32* random) {
    auto* param = getGlobalParam();
    *random = param->mDropItemVelRandomRupeeRabbit.ref();
    velocity->x = 0;
    velocity->y = param->mDropItemVelYRupeeRabbit.ref();
    velocity->z = param->mDropItemVelXZRupeeRabbit.ref();
}

void getRupeeDropVelocity(sead::Vector3f* velocity, f32* random) {
    auto* param = getGlobalParam();
    *random = param->mDropItemVelRandomItemRupeeOnly.ref();
    velocity->x = 0;
    velocity->y = param->mDropItemVelYItemRupeeOnly.ref();
    velocity->z = param->mDropItemVelXZItemRupeeOnly.ref();
}

bool getMapUnitString(sead::SafeString* value, ksys::act::Actor* actor,
                      const sead::SafeString& key) {
    auto* root_ai = actor->getRootAi();
    if (root_ai && root_ai->getMapUnitParam(value, key))
        return true;

    const char* str = nullptr;
    if (actor->getMapObjIter().tryGetParamStringByKey(&str, key)) {
        *value = str;
        return true;
    }

    *value = sead::SafeString::cEmptyString;
    return false;
}

bool getDropActor(sead::SafeString* value, ksys::act::Actor* actor) {
    return getMapUnitString(value, actor, "DropActor");
}

bool getDropTable(sead::SafeString* value, ksys::act::Actor* actor) {
    return getMapUnitString(value, actor, "DropTable");
}

}  // namespace

void DropData::setFlagsFromDamage(ksys::act::IDamageManager* damage_mgr, bool x) {
    auto* mgr = sead::DynamicCast<DamageMgr>(damage_mgr);
    if (!mgr || s32(mgr->getDamage()) <= 0)
        return;

    const bool happy = mgr->hasStasisDamageQueued() ? mgr->checkQueuedStasisDamageFlag(3) :
                                                      mgr->checkDamageFlags(3);
    changeFlag(Flag_Happy, happy);

    if (!x)
        changeFlag(Flag_Bomb, mgr->getField50() == 4);

    const auto cause = mgr->getCause();
    changeFlag(Flag_Burnout, cause.getType() == ksys::act::DamageCause::Type::Fire);
    changeFlag(Flag_Iced, cause.getType() == ksys::act::DamageCause::Type::Ice);
    changeFlag(Flag_Electronic, cause.isElectric());
    changeFlag(Flag_Boiled, cause.getType() == ksys::act::DamageCause::Type::Boiled);
}

bool DropData::getDropVelocity(const sead::SafeString& item_name, sead::Vector3f* velocity,
                               f32* random) const {
    if (mFlags.isOn(Flag_Bomb)) {
        getBombDropVelocity(velocity, random);
        return true;
    }
    if (mFlags.isOn(Flag_RupeeRabbit)) {
        getRupeeRabbitDropVelocity(velocity, random);
        return true;
    }
    if (ksys::act::hasTag(item_name, ksys::act::tags::Rupee)) {
        getRupeeDropVelocity(velocity, random);
        return true;
    }

    return false;
}

bool DropData::getDropAngVelFromBomb(f32* ang_vel, f32* random) const {
    if (!mFlags.isOn(Flag_Bomb))
        return false;

    auto* param = getGlobalParam();
    *ang_vel = param->mDropItemAngVelFromBomb.ref();
    *random = param->mDropItemAngVelRandomFromBomb.ref();
    return true;
}

bool DropData::initActualTable(Table* table, const sead::SafeString& table_name,
                               const ksys::res::Drop* drop, const sead::Vector3f& pos) {
    const s32 table_idx = drop->findTableIndex(table_name);
    if (table_idx == -1)
        return false;

    const s32 repeat_num = drop->getRepeatNum(table_idx);
    const s32 approach_type = drop->getApproachType(table_idx);
    const s32 occurrence_speed_type = drop->getOccurrenceSpeedType(table_idx);

    for (s32 i = 0; i < repeat_num; ++i) {
        const auto& drop_name = drop->getRandomDropFromTable(table_idx);
        sead::SafeString name;
        ksys::act::getEcosystemActorName(&name, drop_name, pos);
        if (name.isEmpty())
            continue;

        for (auto& item : *table) {
            if (item.num == 0) {
                item.num = 1;
                item.name = name;
                item.approach_type = approach_type;
                item.occurrence_speed_type = occurrence_speed_type;
                mFlags.set(Flag_HasItems);
                break;
            }
            if (item.name == name && item.approach_type == approach_type &&
                item.occurrence_speed_type == occurrence_speed_type) {
                ++item.num;
                mFlags.set(Flag_HasItems);
                break;
            }
        }
    }
    return true;
}

void DropData::initTable(const sead::SafeString& table_name, s32 type, const ksys::res::Drop* drop,
                         const sead::Vector3f& pos, ksys::act::Actor* actor,
                         const sead::SafeString& arrow_name) {
    auto& table = mTables[type];
    for (s32 i = 0; i < NumItems; ++i)
        table(i).num = 0;

    sead::FixedSafeString<128> name;
    if (type == 0) {
        name.copy(table_name);
    } else {
        if (type != s32(TableType::Happy) && type != s32(TableType::Rain) && !arrow_name.isEmpty())
            return;

        if (table_name == sTableNames[0])
            name.copy(getTableName(type));
        else
            name.format("%s_%s", table_name.cstr(), getTableName(type));
    }

    const s32 length = name.calcLength();
    s32 num = 2;
    for (s32 i = 1; i < 10; ++i, ++num) {
        if (!initActualTable(&table, name, drop, pos))
            break;
        mAvailableTables.setBit(type);
        name.trim(length);
        name.appendWithFormat("%d", num);
    }
}

void DropData::initFromActor(ksys::act::Actor* actor) {
    sead::SafeString drop_actor;
    getDropActor(&drop_actor, actor);
    init(actor, drop_actor);
}

void DropData::init(ksys::act::Actor* actor, const sead::SafeString& drop_actor) {
    mFlags.reset(Flag_HasItems);

    const auto* drop = actor->getParam()->getRes().mDropTable;
    auto* root_ai = actor->getRootAi();
    sead::SafeString table_name;
    sead::SafeString arrow_name;

    if (drop_actor.isEmpty()) {
        if (!getDropTable(&table_name, actor) || table_name == sTableNames[0]) {
            if (root_ai && root_ai->getMapUnitParam(&arrow_name, "ArrowName")) {
                if (drop->findTableIndex(arrow_name) >= 0) {
                    table_name = arrow_name;
                } else {
                    table_name = sTableNames[0];
                    arrow_name = "";
                }
            } else {
                table_name = sTableNames[0];
            }
        }

        sead::Vector3f pos;
        actor->getMtx().getTranslation(pos);
        mAvailableTables.makeAllZero();
        for (s32 i = 0; i < NumTables; ++i)
            initTable(table_name, i, drop, pos, actor, arrow_name);
    } else {
        mAvailableTables.setDirect(1);
        for (s32 i = 0; i < NumTables; ++i) {
            for (s32 j = 0; j < NumItems; ++j)
                mTables(i)(j).num = 0;
        }

        sead::Vector3f pos;
        actor->getMtx().getTranslation(pos);
        sead::SafeString name;
        ksys::act::getEcosystemActorName(&name, drop_actor, pos);
        if (!name.isEmpty()) {
            auto& item = mTables(0)(0);
            item.name = name;
            item.num = 1;
            item.approach_type = 2;
            item.occurrence_speed_type = 0;
        }
    }
}

DropData* makeDropData(ksys::act::Actor* actor, sead::Heap* heap) {
    sead::SafeString drop_actor;
    if ((!getDropActor(&drop_actor, actor) || drop_actor.isEmpty()) &&
        actor->getParam()->isDummyParam(ksys::res::ActorLink::User::DropTable)) {
        return nullptr;
    }

    if (ksys::StageInfo::sIsAocField && ksys::act::isEnemyProfile(actor))
        return nullptr;

    auto* data = new (heap) DropData;
    if (data)
        data->init(actor, drop_actor);
    return data;
}

void DropData::destroy(DropData* data) {
    if (data)
        delete data;
}

bool DropData::preloadDropsMaybe(ksys::act::Actor* actor) {
    if (!mFlags.isOn(Flag_HasItems))
        return false;

    auto* mgr = ksys::map::ActorPreLoadMgr::instance();
    auto* entry = mgr->addEntryMaybe(actor);
    if (!entry)
        return false;

    sead::Vector3f pos;
    actor->getHomePos(&pos);
    for (const auto& table : mTables) {
        for (const auto& item : table) {
            if (item.num <= 0)
                break;
            mgr->preloadActorMaybe(entry, item.name);
        }
    }
    return true;
}

void DropData::resetPreloadActorsMaybe(ksys::act::Actor* actor) {
    ksys::map::ActorPreLoadMgr::instance()->removeEntryMaybe(actor);
}

void DropData::getTable(sead::Buffer<Item>* items, sead::Buffer<Item>* happy_items,
                        const sead::Vector3f& pos) {
    s32 type;
    if (mFlags.isOn(Flag_Burnout)) {
        type = s32(TableType::Burnout);
    } else if (mFlags.isOn(Flag_Iced)) {
        type = s32(TableType::Iced);
    } else if (mFlags.isOn(Flag_Electronic)) {
        type = s32(TableType::Electronic);
    } else if (mFlags.isOn(Flag_Boiled)) {
        type = s32(TableType::Boiled);
    } else if (mAvailableTables.isOnBit(s32(TableType::Rain)) &&
               ksys::world::Manager::instance()->isRaining(pos)) {
        type = s32(TableType::Rain);
    } else {
        type = s32(TableType::Normal);
        if (isHappy())
            happy_items->setBuffer(NumItems, mTables(s32(TableType::Happy)).getBufferPtr());
    }

    const s32 table = mAvailableTables.isOffBit(type) ? s32(TableType::Normal) : type;
    items->setBuffer(NumItems, mTables(table).getBufferPtr());
}

void makeNormalDropTableName(sead::BufferedSafeString* name, s32 index) {
    if (index <= 1)
        name->copy(sTableNames[0]);
    else
        name->format("%s%d", sTableNames[0], index);
}

}  // namespace uking::act
