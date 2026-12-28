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
        struct Name {
            virtual void m0();
            virtual const sead::SafeString& get() const;
        };

        struct Object {
            u8 _0[0x28];
            /* 0x28 */ Name* name;
        };

        // 0x0000007100d8d1e0
        const sead::Vector3f& getPosition() const;
        Object* getObject() const { return mObject; }

    private:
        u8 _0[0x80];
        /* 0x80 */ Object* mObject;
    };

    struct HeatSourceRef {
        /* 0x00 */ HeatSource* source;
        /* 0x08 */ u8 _8[0x16 - 0x8];
        // FIXME: figure out the difference
        /* 0x16 */ u8 level1;
        /* 0x17 */ u8 level2;
    };

    virtual ~Chemical();

    s32 getNumObjects() const { return mObjects.size() + mNumExtraObjects; }

    /// Checks the state of every object that has rigid attribute 4.
    // TODO: figure out what the attribute and the state are. The name is a guess based on
    // uking::act::isActorDeadOrDying.
    bool isBurntOutMaybe();
    void sub_7100D91098(bool on);

    bool isLightningStrikeTarget() const;
    // 0x0000007100d9155c
    sead::Vector3f getPositionMaybe() const;
    bool isOnFire() const { return _b8 & 4; }
    bool isFlag10Set() const { return _b8 & 0x10; }
    // 0x0000007100d914c0
    s32 sub_7100D914C0() const;
    // 0x0000007100d91508
    bool sub_7100D91508() const;
    u8 getFireResistantLevel() const { return mFireResistantLevel; }
    u8 getC0() const { return _c0; }
    bool isFlag40Set() const { return _b8 & 0x40; }
    HeatSource* getHeatSource() const { return mHeatSource->source; }
    s32 getHeatLevelMaybe() const {
        return sead::Mathi::max(mHeatSource->level1, mHeatSource->level2);
    }
    f32 getVoltage() const { return mVoltage; }

    void set14c(f32 value) { _14c = value; }
    f32 getIceRatioMaybe() const { return mIceRatioMaybe; }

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
    /* 0x150 */ u8 _150[0x180 - 0x150];
    /* 0x180 */ u8 mFireResistantLevel;
    /* 0x181 */ u8 _181[0x19c - 0x181];
    /* 0x19c */ f32 mIceRatioMaybe;
    /* 0x1a0 */ u8 _1a0[0x1b8 - 0x1a0];
    /* 0x1b8 */ f32 mVoltage;
};

}  // namespace ksys::act
