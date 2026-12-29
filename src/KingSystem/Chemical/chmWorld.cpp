#include "KingSystem/Chemical/chmWorld.h"
#include <cmath>
#include <thread/seadThread.h>
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Chemical/chmElementInstance.h"
#include "KingSystem/Chemical/chmObjectHolder.h"
#include "KingSystem/Chemical/chmSystem.h"
#include "KingSystem/System/VFR.h"

namespace ksys {

// 0x0000007100f3d304
s32 getSceneStatus();

}  // namespace ksys

namespace ksys::chm {

namespace {

/// Copy of the parameters in SystemConfig::World.
struct Params {
    f32 heat_transfer_speed_rate = 24;
    f32 fire_heat_transfer_speed_rate = 2;
    f32 conduction_speed_rate_log = -5;
    f32 fire_extra_radius = 0.3f;
    f32 player_fire_margin = 0.3f;
    f32 electricity_extra_radius_rate = 30;
    f32 electric_water_extra_radius_rate = 300;
    f32 min_ice_size = 0.5f;
    f32 burn_speed_rate = 0.1f;
    f32 evaporation_speed_rate = 24;
    f32 ice_heat_cheat_threshold = 410000;
    f32 ice_heat_cheat_rate = 0.5f;
    f32 ice_melt_ratio_env_temp = 0.05f;
    f32 ice_melt_ratio_warm_air = 0.5f;
    f32 ice_melt_ratio_fire = 1;
    f32 ice_melt_ratio_fire2 = 10;
    f32 wind_lift_rate = 0.1f;
    f32 character_ignition_count = 90;
    f32 object_ignition_count = 90;
    f32 offensive_rigid_radius = 1;
    f32 lightning_distance = 25;
};

Params sParams;

}  // namespace

f32 World::getHeatTransferSpeedRate() const {
    return sParams.heat_transfer_speed_rate;
}

f32 World::getFireHeatTransferSpeedRate() const {
    return sParams.fire_heat_transfer_speed_rate;
}

f32 World::getConductionSpeedRate() const {
    return std::pow(10.0f, sParams.conduction_speed_rate_log);
}

f32 World::getFireExtraRadius() const {
    return sParams.fire_extra_radius;
}

f32 World::getPlayerFireMargin() const {
    return sParams.player_fire_margin;
}

f32 World::getElectricityExtraRadiusRate() const {
    return sParams.electricity_extra_radius_rate;
}

f32 World::getElectricWaterExtraRadiusRate() const {
    return sParams.electric_water_extra_radius_rate;
}

f32 World::getMinIceSize() const {
    return sParams.min_ice_size;
}

f32 World::getBurnSpeedRate() const {
    return sParams.burn_speed_rate;
}

f32 World::getEvaporationSpeedRate() const {
    return sParams.evaporation_speed_rate;
}

f32 World::getIceHeatCheatThreshold() const {
    return sParams.ice_heat_cheat_threshold;
}

f32 World::getIceHeatCheatRate() const {
    return sParams.ice_heat_cheat_rate;
}

f32 World::getIceMeltRatioEnvTemp() const {
    return sParams.ice_melt_ratio_env_temp;
}

f32 World::getIceMeltRatioWarmAir() const {
    return sParams.ice_melt_ratio_warm_air;
}

f32 World::getIceMeltRatioFire() const {
    return sParams.ice_melt_ratio_fire;
}

f32 World::getIceMeltRatioFire2() const {
    return sParams.ice_melt_ratio_fire2;
}

f32 World::getWindLiftRate() const {
    return sParams.wind_lift_rate;
}

f32 World::getCharacterIgnitionCount() const {
    return sParams.character_ignition_count;
}

f32 World::getObjectIgnitionCount() const {
    return sParams.object_ignition_count;
}

f32 World::getOffensiveRigidRadius() const {
    return sParams.offensive_rigid_radius;
}

World::World() {
    for (auto& conductor : mConductors) {
        conductor.pos.set(0, 0, 0);
        conductor.flag = false;
    }
}

// NON_MATCHING: two consecutive stores are not merged
World* World::create(const InitArg& arg, sead::Heap* heap) {
    auto* world = new (heap) World;
    world->init(arg, heap);
    System::instance()->addWorld(world);
    return world;
}

void World::init(const InitArg& arg, sead::Heap* heap) {
    mConfig = &SystemConfig::instance()->getWorld(arg.config_name);
    mObjects.allocBuffer(arg.max_num_objects, heap);
    mObjects.clear();
    mTempObjects.allocBuffer(arg.max_num_objects, heap);
    mTempObjects.clear();
    mElements.allocBuffer(arg.max_num_elements, heap);
    mElements.clear();
    mTempElements.allocBuffer(arg.max_num_elements, heap);
    mTempElements.clear();
    mObjectQueue.init(arg.max_num_objects, heap);
    mElementQueue.init(arg.max_num_objects, heap);
    mTempElementQueue.init(arg.max_num_objects, heap);
    mElementFactory = arg.element_factory;

    sParams.heat_transfer_speed_rate = mConfig->heat_transfer_speed_rate.ref();
    sParams.fire_heat_transfer_speed_rate = mConfig->fire_heat_transfer_speed_rate.ref();
    sParams.conduction_speed_rate_log = mConfig->conduction_speed_rate_log.ref();
    sParams.evaporation_speed_rate = mConfig->evaporation_speed_rate.ref();
    sParams.burn_speed_rate = mConfig->burn_speed_rate.ref();
    sParams.fire_extra_radius = mConfig->fire_extra_radius.ref();
    sParams.player_fire_margin = mConfig->player_fire_margin.ref();
    sParams.electricity_extra_radius_rate = mConfig->electricity_extra_radius_rate.ref();
    sParams.electric_water_extra_radius_rate = mConfig->electric_water_extra_radius_rate.ref();
    sParams.min_ice_size = mConfig->min_ice_size.ref();
    sParams.ice_heat_cheat_threshold = mConfig->ice_heat_cheat_threshold.ref();
    sParams.ice_heat_cheat_rate = mConfig->ice_heat_cheat_rate.ref();
    sParams.ice_melt_ratio_env_temp = mConfig->ice_melt_ratio_env_temp.ref();
    sParams.ice_melt_ratio_warm_air = mConfig->ice_melt_ratio_warm_air.ref();
    sParams.ice_melt_ratio_fire = mConfig->ice_melt_ratio_fire.ref();
    sParams.ice_melt_ratio_fire2 = mConfig->ice_melt_ratio_fire2.ref();
    sParams.wind_lift_rate = mConfig->wind_lift_rate.ref();
    sParams.lightning_distance = mConfig->lightning_distance.ref();
    sParams.character_ignition_count = mConfig->character_ignition_count.ref();
    sParams.object_ignition_count = mConfig->object_ignition_count.ref();
    sParams.offensive_rigid_radius = mConfig->offensive_rigid_radius.ref();
}

void World::destroy() {
    System::instance()->removeWorld(this);
    delete this;
}

World::InitArg::InitArg() = default;

World::~World() {
    mObjects.freeBuffer();
    mTempObjects.freeBuffer();
    mElements.freeBuffer();
    mTempElements.freeBuffer();
    mObjectQueue.freeBuffer();
    mElementQueue.freeBuffer();
    mTempElementQueue.freeBuffer();
}

void World::updateObjectsFromEnv() {
    sead::ScopedLock<sead::CriticalSection> lock(&mObjectCS);
    for (auto& object : mObjects)
        object.updateFromEnv();
}

void World::resetObjects() {
    mFlags.reset(0x1f8);

    sead::ScopedLock<sead::CriticalSection> lock(&mObjectCS);
    for (auto& object : mObjects)
        object.resetAll();
}

inline void World::deleteElement(ElementInstance* element) {
    element->mFlags.reset(0x20);
    element->onDelete();
    delete element;
}

void World::clear() {
    sead::ScopedLock<sead::CriticalSection> lock(&mObjectCS);
    mObjectQueue.clear();
    for (auto& object : mObjects)
        object.removeFromWorld();

    while (!mElementQueue.isEmpty()) {
        auto* element = mElementQueue.pop();
        if (!element)
            break;
        deleteElement(element);
    }

    sead::ScopedLock<sead::CriticalSection> element_lock(&mElementCS);
    for (auto& element : mElements)
        deleteElement(&element);
    mElements.clear();
}

ElementInstance* World::createElement(const ElementCreateArg& arg) {
    if (!mElementFactory || arg.name.isEmpty() || arg.name == "----")
        return nullptr;

    auto* element = mElementFactory->create(arg);
    return element ? element->getInstance() : nullptr;
}

void World::requestLightning(sead::Vector3f pos, f32 a, f32 b, f32 c, f32 d, bool flag) {
    mFlags.set(0x10);
    if (flag)
        mFlags.set(0x100);
    mLightningPos = pos;
    _17c = a;
    _180 = b;
    _184 = c;
    _194 = d;
}

void World::requestLightningStrike(sead::Vector3f pos, f32 a, f32 b, f32 c, bool flag) {
    mFlags.set(8);
    if (flag)
        mFlags.set(0x100);
    mLightningPos = pos;
    _17c = a;
    _180 = b;
    _184 = c;
}

void World::sub_7100D9AE24(sead::Vector3f pos) {
    mFlags.set(0x20);
    _188 = pos;
}

void World::sub_7100D9AE40(sead::Vector3f pos) {
    mFlags.set(0x40);
    _188 = pos;
}

void World::sub_7100D9AE5C() {
    mFlags.set(0x80);
}

ElementInstance* World::getElement(s32 idx) const {
    if (idx < mElements.size())
        return mElements[idx];
    return nullptr;
}

s32 World::getNumElements() const {
    return mElements.size();
}

// NON_MATCHING: regalloc
bool World::getElementInfoWithLock(sead::Vector3f* pos, f32* radius, bool* active, s32 idx) {
    sead::ScopedLock<sead::CriticalSection> lock(&mElementCS);
    return getElementInfo(pos, radius, active, idx);
}

bool World::getElementInfo(sead::Vector3f* pos, f32* radius, bool* active, s32 idx) const {
    auto* element = getElement(idx);
    if (!element)
        return false;

    *active = true;
    if (element->mFlags.isOn(0x400) || element->getType() == ElementType::Water ||
        element->getType() == ElementType::Air) {
        *active = false;
        return true;
    }

    *pos = element->getCachedPosition();
    *radius = element->_54;
    return true;
}

void World::nullsub_3809() {}

bool World::requestAddElement(ElementInstance* element) {
    element->mFlags.set(0x20);
    return mElementQueue.push(element);
}

bool World::requestAddObject(act::Chemical* object) {
    System::notifyDebugMaybe(this);
    return mObjectQueue.push(object);
}

void World::removeObject(act::Chemical* object) {
    sead::ScopedLock<sead::CriticalSection> lock(&mObjectCS);
    sead::ScopedLock<sead::CriticalSection> queue_lock(&mObjectQueueCS);
    System::notifyDebugMaybe(this);

    s32 idx = 0;
    for (auto& it : mObjects) {
        if (&it == object) {
            System::notifyDebugMaybe(this);
            mObjects.erase(idx);
        } else {
            ++idx;
        }
    }

    mObjectQueue.erase(object);
    object->onWorldChanged(nullptr, true);
}

inline bool World::hasObject(const act::Chemical* object) const {
    for (const auto& it : mObjects) {
        if (object == &it)
            return true;
    }
    return false;
}

inline void World::addRequestedElements() {
    while (!mElementQueue.isEmpty()) {
        auto* element = mElementQueue.pop();
        if (!element)
            break;

        if (mElements.isFull())
            deleteElement(element);
        else
            mElements.pushBack(element);
    }
}

// NON_MATCHING: regalloc, address of the element array
void World::preCalc() {
    if (mFlags.isOff(0x200000))
        return;
    if (getSceneStatus() == 5)
        return;

    const s32 scene_status = getSceneStatus();
    addRequestedElements();

    {
        sead::ScopedLock<sead::CriticalSection> lock(&mElementCS);
        mTempElements.clear();
        for (auto& element : mElements) {
            if (element.mFlags.isOn(1) && element.requestDelete(true)) {
                if (scene_status != 1 || element.mFlags.isOn(0x80)) {
                    System::notifyDebugMaybe(this);
                    element.mFlags.reset(0x20);
                    delete &element;
                    continue;
                }
            }
            mTempElements.pushBack(&element);
        }

        mElements.clear();
        for (auto& element : mTempElements)
            mElements.pushBack(&element);
    }

    {
        sead::ScopedLock<sead::CriticalSection> lock(&mObjectCS);
        sead::ScopedLock<sead::CriticalSection> queue_lock(&mObjectQueueCS);
        while (!mObjectQueue.isEmpty()) {
            auto* object = mObjectQueue.pop();
            if (!object || mObjects.isFull())
                break;

            if (hasObject(object))
                continue;

            System::notifyDebugMaybe(this);
            mObjects.pushBack(object);
            object->onWorldChanged(this, false);
        }
    }

    {
        sead::ScopedLock<sead::CriticalSection> lock(&mObjectCS);
        mTempObjects.clear();
        for (auto& object : mObjects) {
            if (object._8.isOn(0x10))
                object.onWorldChanged(nullptr, false);
            else
                mTempObjects.pushBack(&object);
        }

        mObjects.clear();
        for (auto& object : mTempObjects)
            mObjects.pushBack(&object);
    }

    addRequestedElements();
}

// NON_MATCHING: regalloc, a load is narrowed
void World::calcObjects() {
    if (mFlags.isOff(0x200000))
        return;

    const bool was_paused = mFlags.isOn(0x80000);
    const bool was_100000 = mFlags.isOn(0x100000);
    const bool is_active = getSceneStatus() == 0;
    const bool is_40000 = mFlags.isOn(0x40000);
    const bool paused = !is_active || mFlags.isOff(0x200000);
    mFlags.change(0x80000, paused);
    mFlags.change(0x100000, is_40000);

    if (was_100000 != is_40000 || was_paused != paused) {
        const bool was_stopped = was_paused || was_100000;
        const bool stopped = is_40000 || paused;
        for (auto it = mElements.begin(), end = mElements.end(); it != end; ++it) {
            if (!it->mElement)
                continue;

            if (it->mElement->m9()) {
                if (was_paused != paused)
                    it->mElement->m33(paused, false, true);
            } else if (was_stopped != stopped) {
                it->mElement->m33(stopped, is_40000, paused);
            }
        }
    }

    for (auto& element : mElements)
        element.updatePosition();

    s32 num_conductors = 0;
    const f32 num_objects = mObjects.size();
    for (s32 i = 0; i < num_objects; ++i) {
        auto* object = mObjects[i];
        object->updateAddedState();
        if (num_conductors < mConductors.size() && object->hasMaterialAttributes(0x10)) {
            const sead::Vector3f pos = object->getPositionMaybe();
            mConductors[num_conductors].pos.set(pos.x, pos.y, pos.z);
            mConductors[num_conductors].flag = object->_c.isOn(0x2000000);
            ++num_conductors;
        }
    }
    mNumConductors = num_conductors;

    if (++mUpdateIdx >= mUpdateInterval)
        mUpdateIdx = 0;
}

void World::updateObjects(f32 start, f32 end) {
    if (mFlags.isOff(0x200000))
        return;

    const bool paused = mFlags.isOn(0x80000);
    const f32 count = VFR::instance()->getDeltaFrame();
    const s32 begin_idx = mObjects.size() * start;
    const s32 end_idx = mObjects.size() * end;

    for (s32 i = begin_idx; i < end_idx; ++i) {
        auto* object = mObjects[i];
        auto* holder = object->mHolder;
        if (!holder || holder->m17())
            continue;

        if (paused) {
            object->sub_7100D94848(count);
            holder->onUpdated();
            continue;
        }

        bool skip = false;
        if (mFlags.isOff(0x8000) && object->_8.isOn(0x20))
            skip = object->mId % mUpdateInterval != mUpdateIdx;

        const bool x = holder->m14();
        if (!skip && !x) {
            object->sub_7100D948D0(count);
            object->updateState(true);
        } else {
            object->sub_7100D94848(count);
        }
        holder->onUpdated();
    }
}

bool World::canBeStruckByLightning(const act::Chemical* object, const sead::Vector3f& pos,
                                   bool requested) const {
    if (object->mHolder && object->mHolder->m17())
        return false;
    if (object->mEnvInfo && object->mEnvInfo->flags.isOn(0x28))
        return false;
    if (!object->isLightningTargetMaybe())
        return false;

    if (pos.x != 0.0f || pos.y != 0.0f || pos.z != 0.0f) {
        const auto object_pos = object->getPositionMaybe();
        const sead::Vector2f distance(object_pos.x - pos.x, object_pos.z - pos.z);
        if (distance.length() > sParams.lightning_distance)
            return false;
    }

    if (requested && object->_c.isOff(0x50000))
        return false;

    if (object->isElectrifiable2() && object->_c.isOn(0x2000000))
        return false;

    return true;
}

}  // namespace ksys::chm
