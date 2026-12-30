#pragma once

#include <container/seadBuffer.h>
#include <container/seadOrderedSet.h>
#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <math/seadMathCalcCommon.h>
#include <prim/seadEnum.h>
#include <prim/seadTypedBitFlag.h>
#include <thread/seadAtomic.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class RigidBody;
}

namespace ksys::act {

class AwarenessDeferredJob;
class AwarenessInstance;

class Awareness {
    SEAD_SINGLETON_DISPOSER(Awareness)

    Awareness() = default;
    virtual ~Awareness();

public:
    struct InitArg {
        int num_instances_max;
        // TODO: rename
        int num_links_max;
        int num_links2_max;
    };

    bool init(const InitArg& arg, sead::Heap* heap);
    bool initBeforeStageGen();
    void setPaused(bool paused);
    void setEventActive(bool active);
    void calc();

    bool addLink(const BaseProcLink& link) { return mLinks.add(link); }
    bool addLink(phys::RigidBody* body) { return mLinks.add(body); }
    bool addLink2(const BaseProcLink& link, sead::BitFlag8 sensor_mask,
                  const sead::BitFlag32& flags = -1) {
        return mLinks2.add(link, sensor_mask, flags);
    }
    bool addLink2(phys::RigidBody* body, sead::BitFlag8 sensor_mask,
                  const sead::BitFlag32& flags = -1) {
        return mLinks2.add(body, sensor_mask, flags);
    }
    bool removeLink2(phys::RigidBody* body) { return mLinks2.remove(body); }
    bool isFlag0Set() const { return mFlags.isOnBit(Flag(Flag::_0)); }
    void addJob(AwarenessDeferredJob* job) { mUnk.add(job); }
    void removeJob(AwarenessDeferredJob* job) { mUnk.remove(job); }
    void setFlag0() { setFlag(Flag::_0); }

    SEAD_ENUM(WeatherIdx, Bluesky, Cloudy, Rain, HeavyRain, Snow, HeavySnow, ThunderStorm, ThunderRain, BlueskyRain)

    /// See AwarenessInstance::calc2.
    static sead::BitFlag32 sFlagsA0c;
    static const u32 cNumInstancesA;

    static f32 getWeatherScale(s32 type, WeatherIdx weather);
    static f32 getLevelScale(s32 type);
    static f32 getScale1();
    static f32 getScale2();
    static f32 getScale3();
    static f32 getScale4();
    /// @return 0 if there is no filter with that name.
    sead::BitFlag32 getTerrorFilterFlags(const char* name) const;
    sead::BitFlag32 getSensorFilterFlags(const char* name) const;

private:
    friend class AITerror;
    friend class AwarenessInstance;
    friend class AwarenessSource;

    SEAD_ENUM(Flag, _0, Paused, _2, _3, EventActive, _5, _6)

    // FIXME: rename
    struct Unk1 {
        virtual ~Unk1() { finalize(); }
        void finalize();
        void calc();
        void add(AwarenessDeferredJob* job);
        void remove(AwarenessDeferredJob* job);
        void popFront();

        AwarenessDeferredJob* first{};
        AwarenessDeferredJob* last{};
    };

    struct TerrorFilter {
        bool operator<(const TerrorFilter& rhs) const { return target < rhs.target; }

        u32 flags;
        u32 target;
    };

    struct SensorFilter {
        bool operator<(const SensorFilter& rhs) const { return target < rhs.target; }

        u32 flags;
        u32 target;
    };

    struct SensorFilterBuffer {
        bool operator<(const SensorFilterBuffer& rhs) const { return target < rhs.target; }

        union Params {
            struct {
                int system;
                int sense;
                int sight;
                int worry;
                int hearing;
            };
            sead::SafeArray<int, 5> raw;
        };
        Params params;
        u32 target;
    };

    struct InstanceRef {
        AwarenessInstance* instance{};
    };

    struct Instances {
        ~Instances() { instances.freeBuffer(); }
        bool registerInstance(AwarenessInstance* instance);
        void deregisterInstance(AwarenessInstance* instance);
        void calc();
        void calcForEvent(bool check_334);
        AwarenessInstance*& get(int i) { return instances[i].instance; }
        AwarenessInstance*& operator[](int i) { return get(i); }

        sead::Buffer<InstanceRef> instances;
        int count = 0;
        int ticks = 0;
        sead::CriticalSection critical_section;
    };

    // FIXME: rename
    struct Link {
        BaseProcLink link;
        phys::RigidBody* body{};
    };

    // FIXME: rename
    struct Link2 {
        Link2() { sensor_mask = 0; }
        BaseProcLink link;
        sead::BitFlag8 sensor_mask;
        sead::BitFlag32 flags;
        phys::RigidBody* body{};
    };

    // FIXME: rename
    struct Links {
        bool add(const BaseProcLink& link);
        bool add(phys::RigidBody* body);
        void calc();

        s32 size() const { return sead::Mathi::min(buffer.size(), count); }
        Link* get(s32 idx) { return idx < size() ? &buffer[idx] : nullptr; }

        sead::Buffer<Link> buffer;
        sead::Atomic<int> count;
    };

    // FIXME: rename
    struct Links2 {
        bool add(BaseProc* proc, sead::BitFlag8 sensor_mask, const sead::BitFlag32& flags);
        bool add(const BaseProcLink& link, sead::BitFlag8 sensor_mask,
                 const sead::BitFlag32& flags);
        bool add(phys::RigidBody* body, sead::BitFlag8 sensor_mask, const sead::BitFlag32& flags);
        bool remove(phys::RigidBody* body);
        void calc();

        s32 size() const { return sead::Mathi::min(buffer.size(), count); }
        Link2* get(s32 idx) { return idx < size() ? &buffer[idx] : nullptr; }

        sead::Buffer<Link2> buffer;
        sead::Atomic<int> count;
    };

    void finalize();
    bool loadSystemData();

    bool checkFlag(Flag flag) const { return (1u << flag) & mFlags.getDirect(); }
    const SensorFilterBuffer::Params* getSensorFilterBuffer(const char* name) const;

    bool isStopped() const { return checkFlag(Flag::EventActive) || checkFlag(Flag::Paused); }

    void setFlag(Flag flag) { mFlags.setBit(flag); }
    void resetFlag(Flag flag) { mFlags.resetBit(flag); }

    Instances mInstances;
    Links mLinks;
    Links2 mLinks2;
    Unk1 mUnk;
    sead::OrderedSet<TerrorFilter> mTerrorFilters;
    sead::OrderedSet<SensorFilter> mSensorFilters;
    sead::OrderedSet<SensorFilterBuffer> mSensorFilterBuffers;
    sead::BitFlag8 mFlags;
    sead::Heap* mHeap{};
};
KSYS_CHECK_SIZE_NX150(Awareness, 0x138);

}  // namespace ksys::act
