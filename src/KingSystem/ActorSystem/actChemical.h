#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <math/seadVector.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

// TODO: incomplete
class Chemical {
public:
    // TODO: chm::Object?
    class HeatSource {
    public:
        // 0x0000007100d8d1e0
        const sead::Vector3f& getPosition() const;
    };

    struct HeatSourceRef {
        HeatSource* source;
    };

    virtual ~Chemical();

    s32 getNumObjects() const { return mObjects.size() + mNumExtraObjects; }

    /// Checks the state of every object that has rigid attribute 4.
    // TODO: figure out what the attribute and the state are. The name is a guess based on
    // uking::act::isActorDeadOrDying.
    bool isBurntOutMaybe();
    void sub_7100D91098(bool on);

    bool isLightningStrikeTarget() const;
    bool isOnFire() const { return _b8 & 4; }
    u8 getC0() const { return _c0; }
    bool isFlag40Set() const { return _b8 & 0x40; }
    HeatSource* getHeatSource() const { return mHeatSource->source; }
    f32 getVoltage() const { return mVoltage; }

    void set14c(f32 value) { _14c = value; }

    void setPowerEnabledMaybe(bool enabled);
    void setVoltage(f32 voltage);

private:
    // TODO: chm::Object
    struct Object {
        u8 _0[0x198];
        bool mLightningStrikeEnabled;
        u8 _199[0x1b0 - 0x199];
        Chemical* mLightningStrikeTarget;
        u8 _1b8[0x2d8 - 0x1b8];
    };
    KSYS_CHECK_SIZE_NX150(Object, 0x2d8);

    sead::CriticalSection mCS;
    u8 _48[0x10];
    sead::Buffer<Object> mObjects;
    u8 _68[0x8];
    sead::Buffer<Object> mExtraObjects;
    s32 mNumExtraObjects;
    /* 0x084 */ u8 _84[0x90 - 0x84];
    /* 0x090 */ HeatSourceRef* mHeatSource;
    /* 0x098 */ u8 _98[0xb8 - 0x98];
    /* 0x0b8 */ u32 _b8;
    /* 0x0bc */ u8 _bc[0xc0 - 0xbc];
    /* 0x0c0 */ u8 _c0;
    /* 0x0c1 */ u8 _c1[0x14c - 0xc1];
    /* 0x14c */ f32 _14c;
    /* 0x150 */ u8 _150[0x1b8 - 0x150];
    /* 0x1b8 */ f32 mVoltage;
};

}  // namespace ksys::act
