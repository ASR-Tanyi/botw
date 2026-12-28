#include "KingSystem/ActorSystem/Awareness/actAwareness.h"
#include <container/seadSafeArray.h>
#include <cstring>
#include <prim/seadScopedLock.h>
#include <utility/aglParameter.h>
#include <utility/aglResParameter.h>
#include "KingSystem/ActorSystem/Awareness/actAwarenessDefs.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessMiscUtils.h"
#include "KingSystem/ActorSystem/actGlobalParameter.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGlobal.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/World/worldEnvMgr.h"
#include "KingSystem/World/worldManager.h"
#include "KingSystem/World/worldWeatherMgr.h"

namespace ksys::act {

SEAD_SINGLETON_DISPOSER_IMPL(Awareness)

sead::BitFlag32 Awareness::sFlagsA0c{0x100010};
const u32 Awareness::cNumInstancesA = 2;

bool Awareness::Instances::registerInstance(AwarenessInstance* instance) {
    auto lock = sead::makeScopedLock(critical_section);

    if (instances.size() <= count)
        return false;

    instances[count].instance = instance;
    ++count;
    return true;
}

void Awareness::Instances::deregisterInstance(AwarenessInstance* instance) {
    auto lock = sead::makeScopedLock(critical_section);

    for (int i = 0; i < count; ++i) {
        if (instances[i].instance == instance) {
            // Swap and remove. The instance order doesn't matter here.
            --count;
            instances[i] = instances[count];
            break;
        }
    }
}

bool Awareness::Links::add(const BaseProcLink& link) {
    const int idx = count++;
    if (idx >= buffer.size())
        return false;

    auto& entry = buffer[idx];
    entry.link = link;
    entry.body = nullptr;
    return true;
}

bool Awareness::Links::add(phys::RigidBody* body) {
    const int idx = count++;
    if (idx >= buffer.size())
        return false;

    auto& entry = buffer[idx];
    entry.link.reset();
    entry.body = body;
    return true;
}

bool Awareness::Links2::add(BaseProc* proc, sead::BitFlag8 sensor_mask,
                            const sead::BitFlag32& flags) {
    const int idx = count++;
    if (idx >= buffer.size())
        return false;

    auto& entry = buffer[idx];
    entry.link.acquire(proc, false);
    entry.body = nullptr;
    entry.sensor_mask = sensor_mask;
    entry.flags = flags;
    return true;
}

bool Awareness::Links2::add(const BaseProcLink& link, sead::BitFlag8 sensor_mask,
                            const sead::BitFlag32& flags) {
    const int idx = count++;
    if (idx >= buffer.size())
        return false;

    auto& entry = buffer[idx];
    entry.link = link;
    entry.body = nullptr;
    entry.sensor_mask = sensor_mask;
    entry.flags = flags;
    return true;
}

bool Awareness::Links2::add(phys::RigidBody* body, sead::BitFlag8 sensor_mask,
                            const sead::BitFlag32& flags) {
    const int idx = count++;
    if (idx >= buffer.size())
        return false;

    auto& entry = buffer[idx];
    entry.link.reset();
    entry.body = body;
    entry.sensor_mask = sensor_mask;
    entry.flags = flags;
    return true;
}

bool Awareness::Links2::remove(phys::RigidBody* body) {
    const int num = sead::Mathi::min(buffer.size(), count);
    for (int i = 0; i < num; ++i) {
        if (buffer[i].body == body) {
            buffer[i].body = nullptr;
            buffer[i].flags = 0;
            return true;
        }
    }
    return false;
}

Awareness::~Awareness() {
    finalize();
}

void Awareness::finalize() {
    mTerrorFilters.finalize();
    mSensorFilters.finalize();
    mSensorFilterBuffers.finalize();
}

bool Awareness::init(const Awareness::InitArg& arg, sead::Heap* heap) {
    mHeap = heap;

    if (!loadSystemData())
        return false;

    mInstances.instances.allocBufferAssert(arg.num_instances_max, heap);
    if (!mInstances.instances.isBufferReady())
        return false;

    mLinks2.buffer.allocBufferAssert(arg.num_links2_max, heap);
    if (!mLinks2.buffer.isBufferReady())
        return false;

    mLinks.buffer.allocBufferAssert(arg.num_links_max, heap);
    if (!mLinks.buffer.isBufferReady())
        return false;

    return true;
}

// agl::utl::ResParameter::getParam being a pain as usual
#ifdef NON_MATCHING
bool Awareness::loadSystemData() {
    if (!mHeap)
        return false;

    res::Handle handle;
    res::LoadRequest req;
    req.mRequester = "AwarenessSystemData";
    req._26 = false;

    {
        const auto* res = sead::DynamicCast<sead::DirectResource>(
            handle.load("Awareness/TerrorFilter.bawntable", &req));
        if (!res)
            return false;

        const agl::utl::ResParameterArchive archive{res->getRawData()};
        const auto root = archive.getRootList();
        const auto list = agl::utl::getResParameterList(root, "TerrorFilter");
        if (list.getResParameterObjNum() == 0)
            return false;
        if (!mTerrorFilters.allocBuffer(list.getResParameterObjNum(), mHeap))
            return false;

        for (auto it = list.objBegin(); it != list.objEnd(); ++it) {
            const auto obj = it.getObj();
            const u32 target = obj.getParameterObjNameHash();
            u32 flags = 0;
            for (auto it_p = obj.begin(); it_p != obj.end(); ++it_p) {
                const auto param = it_p.getParam();
                const auto enabled = *param.getData<int>();
                if (enabled)
                    flags |= getAwarenessTerrorFlags(param.getParameterNameHash());
            }
            mTerrorFilters.insert(TerrorFilter{flags, target});
        }
    }

    handle.requestUnload2();

    {
        const auto* res = sead::DynamicCast<sead::DirectResource>(
            handle.load("Awareness/SensorFilter.bsft", &req));
        if (!res)
            return false;

        const agl::utl::ResParameterArchive archive{res->getRawData()};
        const auto root = archive.getRootList();
        const auto list = agl::utl::getResParameterList(root, "SensorFilter");
        if (list.getResParameterObjNum() == 0)
            return false;
        if (!mSensorFilters.allocBuffer(list.getResParameterObjNum(), mHeap))
            return false;

        for (auto it = list.objBegin(); it != list.objEnd(); ++it) {
            const auto obj = it.getObj();
            const u32 target = obj.getParameterObjNameHash();
            u32 flags = 0;
            for (auto it_p = obj.begin(); it_p != obj.end(); ++it_p) {
                const auto param = it_p.getParam();
                const auto enabled = *param.getData<int>();
                if (enabled)
                    flags |= getAwarenessSensorFlags(param.getParameterNameHash());
            }
            mSensorFilters.insert(SensorFilter{flags, target});
        }
    }

    handle.requestUnload2();

    {
        const auto* res = sead::DynamicCast<sead::DirectResource>(
            handle.load("Awareness/SensorFilterBuffer.bsfbt", &req));
        if (!res)
            return false;

        const agl::utl::ResParameterArchive archive{res->getRawData()};
        const auto root = archive.getRootList();
        const auto list = agl::utl::getResParameterList(root, "SensorFilterBuffer");
        if (list.getResParameterObjNum() == 0)
            return false;
        if (!mSensorFilterBuffers.allocBuffer(list.getResParameterObjNum(), mHeap))
            return false;

        for (auto it = list.objBegin(); it != list.objEnd(); ++it) {
            const auto obj = it.getObj();
            const u32 target = obj.getParameterObjNameHash();

            SensorFilterBuffer::Params params;
            for (auto it_p = obj.begin(); it_p != obj.end(); ++it_p) {
                const auto param = it_p.getParam();
                std::memcpy(&params.raw[it_p.getIndex()],
                            param.ptrBytes() + param.ptr()->getOffset(), sizeof(int));
                if (it_p.getIndex() >= params.raw.size())
                    return false;
            }

            mSensorFilterBuffers.insert(SensorFilterBuffer{params, target});
        }
    }

    handle.requestUnload2();

    return true;
}
#endif

bool Awareness::initBeforeStageGen() {
    mInstances.count = 0;
    mInstances.ticks = 0;
    mLinks2.count = 0;
    mLinks.count = 0;
    mUnk.finalize();
    setPaused(false);
    return true;
}

void Awareness::setPaused(bool paused) {
    mFlags.changeBit(Flag(Flag::Paused), paused);
    if (paused) {
        mFlags.setBit(Flag(Flag::_2));
    } else {
        mFlags.setBit(Flag(Flag::_6));
    }
}

void Awareness::setEventActive(bool active) {
    mFlags.changeBit(Flag(Flag::EventActive), active);
    if (active) {
        mFlags.setBit(Flag(Flag::_5));
    } else {
        mFlags.setBit(Flag(Flag::_6));
    }
}

void Awareness::calc() {
    if (checkFlag(Flag::Paused)) {
        if (checkFlag(Flag::_2))
            resetFlag(Flag::_2);

    } else if (checkFlag(Flag::EventActive)) {
        if (checkFlag(Flag::_5)) {
            mInstances.calcForEvent(true);
            resetFlag(Flag::_5);
        }

    } else if (checkFlag(Flag::_3)) {
        resetFlag(Flag::_3);

    } else if (checkFlag(Flag::_6)) {
        resetFlag(Flag::_6);

    } else {
        mInstances.calc();
    }

    mUnk.calc();
    mLinks2.calc();
    mLinks.calc();
    resetFlag(Flag::_0);
}

void Awareness::Links2::calc() {
    count = 0;
}

void Awareness::Links::calc() {
    count = 0;
}

void Awareness::Instances::calc() {
    ++ticks;
    for (int i = 0; i < count; ++i) {
        if ((i + ticks) % 8 == 0) {
            get(i)->calc2();
        }
        get(i)->calc();
    }
}

void Awareness::Instances::calcForEvent(bool check_334) {
    for (int i = 0; i < count; ++i) {
        if (!check_334 || get(i)->checkFlag(AwarenessInstance::Flag::_80))
            get(i)->calcForEvent();
    }
}

/// Scales for each weather and each sensor type.
static const f32 sWeatherScales[world::NumWeatherTypes][4] = {
    {1.0, 1.0, 1.0, 1.0}, {1.0, 1.0, 1.0, 1.0}, {1.0, 0.8, 1.0, 1.0},
    {0.9, 0.5, 1.0, 1.0}, {1.0, 0.8, 1.0, 1.0}, {0.7, 0.5, 1.0, 1.0},
    {1.0, 0.8, 1.0, 1.0}, {0.8, 0.5, 1.0, 1.0}, {1.0, 0.8, 1.0, 1.0},
};
static const f32 sBlizzardScales[4] = {0.7, 1.0, 1.0, 1.0};
static const f32 sSandstormScales[4] = {0.8, 0.8, 1.0, 1.0};

f32 Awareness::getWeatherScale(s32 type, WeatherIdx weather) {
    if (weather < 0 || weather > 8)
        return 1.0f;

    if (world::Manager::instance()) {
        if (auto* env_mgr = world::Manager::instance()->getEnvMgr()) {
            if (env_mgr->returnFalse())
                return sead::Mathf::min(sWeatherScales[weather][type], sBlizzardScales[type]);
            if (env_mgr->isInSandstorm())
                return sead::Mathf::min(sWeatherScales[weather][type], sSandstormScales[type]);
        }
    }
    return sWeatherScales[weather][type];
}

f32 Awareness::getLevelScale(s32 type) {
    if (world::Manager::instance()) {
        auto* weather_mgr = world::Manager::instance()->getWeatherMgr();
        if (type == 1 && weather_mgr && weather_mgr->isRaining()) {
            if (auto* global = GlobalParameter::instance()) {
                if (auto* param = global->getGlobalParam())
                    return param->mRainyAwnHearingLevel.ref();
            }
        }
    }
    return 1.0f;
}

f32 Awareness::getScale1() {
    return 1.0f;
}

f32 Awareness::getScale2() {
    return 1.5f;
}

f32 Awareness::getScale3() {
    return 0.6f;
}

f32 Awareness::getScale4() {
    return 0.8f;
}

sead::BitFlag32 Awareness::getTerrorFilterFlags(const char* name) const {
    auto* node = mTerrorFilters.find(TerrorFilter{0, calcAwarenessHash(name)});
    if (!node)
        return 0;
    return node->value().flags;
}

sead::BitFlag32 Awareness::getSensorFilterFlags(const char* name) const {
    auto* node = mSensorFilters.find(SensorFilter{0, calcAwarenessHash(name)});
    if (!node)
        return 0;
    return node->value().flags;
}

// NON_MATCHING: branching: we get a csel for the null check
const Awareness::SensorFilterBuffer::Params*
Awareness::getSensorFilterBuffer(const char* name) const {
    auto* node = mSensorFilterBuffers.find(SensorFilterBuffer{{}, calcAwarenessHash(name)});
    if (!node)
        return nullptr;
    return &node->value().params;
}

}  // namespace ksys::act
