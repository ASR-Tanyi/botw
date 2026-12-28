#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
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
    bool checkFlagsBC(u16 mask) const { return _bc.isOn(mask); }
    bool isFlag2Set() const { return _8.isOn(2); }
    void set190(f32 value) { _190 = value; }
    s32 get68() const { return _68; }
    void setFlag800000(bool on) {
        _c = on ? _c.getDirect() | 0x800000 : _c.getDirect() & ~0x800000;
    }
    sead::BitFlag32& getFlagsC() { return _c; }
    bool isFlag40Set() const { return _b8 & 0x40; }
    HeatSource* getHeatSource() const { return mHeatSource->source; }
    s32 getHeatLevelMaybe() const {
        return sead::Mathi::max(mHeatSource->level1, mHeatSource->level2);
    }
    f32 getVoltage() const { return mVoltage; }

    void set14c(f32 value) { _14c = value; }
    f32 getIceRatioMaybe() const { return mIceRatioMaybe; }

    bool isIgnitable() const {
        return mParam->mAttribute.isOn(1) && mDisabledAttributesMaybe.isOff(1);
    }
    bool isElectrifiable() const {
        return mParam->mAttribute.isOnAll(0x88) && mDisabledAttributesMaybe.isOff(4);
    }
    bool isElectrifiable2() const {
        return mParam->mAttribute.isOnAll(0x108) && mDisabledAttributesMaybe.isOff(4);
    }
    bool isConductiveMaybe() const {
        return mParam->mAttribute.isOn(8) && mDisabledAttributesMaybe.isOff(4);
    }
    // 0x0000007100d91080
    bool sub_7100D91080() const;
    // 0x0000007100d91158
    void sub_7100D91158(bool on);
    // 0x0000007100d91958
    f32 getTemperatureMaybe() const;
    // 0x0000007100d8eee0
    void sub_7100D8EEE0();
    // 0x0000007100d90a40
    void freeze();
    // 0x0000007100d93b84
    void resetVoltageMaybe();
    // 0x0000007100d90858
    void ignite(int a1, int a2, int a3, bool a4, int a5);
    // 0x0000007100d90b78
    void sub_7100D90B78();
    // 0x0000007100d90c2c
    void setIgniteDisabledMaybe(bool disabled);
    // 0x0000007100d90cd8
    void setFreezeDisabledMaybe(bool disabled);
    // 0x0000007100d8eab4
    void sub_7100D8EAB4(s32 x);
    // 0x0000007100d90d7c
    void setElectricityDisabledMaybe(bool disabled);
    // 0x0000007100d90e40
    void sub_7100D90E40(bool on);
    // 0x0000007100d90f60
    void sub_7100D90F60(bool on);
    // 0x0000007100d945ac
    f32 sub_7100D945AC() const;
    // 0x0000007100d945bc
    void sub_7100D945BC(f32 a1, f32 a2, f32 a3);
    s32 get182() const { return _182; }
    f32 get1bc() const { return _1bc; }
    void set1b4(f32 value) { _1b4 = value; }
    f32 getWetRatioMaybe() const { return _c.isOn(0x1000000) ? 0.0f : _190; }
    f32 getEnvWetRatioMaybe() const { return _c.isOn(0x1000000) ? 0.0f : _18c; }
    bool isFlag200Set() const { return _b8 & 0x200; }
    void setPowerEnabledMaybe(bool enabled);
    void setVoltage(f32 voltage);

private:
    // TODO: chm::Object
    struct Object {
        struct Unk {
            virtual void m0();
            virtual void m1();
            virtual void m2();
            virtual void m3();
            virtual void m4();
            virtual void m5();
            virtual void m6();
            virtual void m7();
            virtual void m8();
            virtual void m9();
            virtual void m10();
            virtual void m11();
            virtual void m12();
            virtual void m13();
            virtual void m14();
            virtual bool m15(s32 idx);
        };

        bool isUnk18Active() const { return _18->m15(_288); }

        u8 _0[0x18];
        Unk* _18;
        u8 _20[0x198 - 0x20];
        bool mLightningStrikeEnabled;
        u8 _199[0x1b0 - 0x199];
        Chemical* mLightningStrikeTarget;
        u8 _1b8[0x288 - 0x1b8];
        s32 _288;
        u8 _28c[0x2d8 - 0x28c];
    };
    KSYS_CHECK_SIZE_NX150(Object, 0x2d8);

public:
    // 0x0000007100e380fc, on another class?
    Chemical* sub_7100E380FC(s32 idx);
    // 0x0000007100e3816c, on another class?
    Chemical* sub_7100E3816C(s32 idx);
    s32 getNumExtraObjects() const { return mNumExtraObjects; }
    // 0x0000007100e37fa8, on the base class
    Object* getObject(s32 idx);

private:
    // TODO: chm::Rigid?
    struct Param {
        u8 _0[0x1f0];
        sead::BitFlag32 mAttribute;
    };

    /* 0x08 */ sead::BitFlag8 _8;
    /* 0x0c */ sead::BitFlag32 _c;
    /* 0x10 */ s32 _10;
    u8 _14[0x20 - 0x14];
    /* 0x20 */ Param* mParam;
    u8 _28[0x58 - 0x28];
    sead::Buffer<Object> mObjects;
    /* 0x68 */ s32 _68;
    sead::Buffer<Object> mExtraObjects;
    s32 mNumExtraObjects;
    /* 0x084 */ u8 _84[0x90 - 0x84];
    /* 0x090 */ HeatSourceRef* mHeatSource;
    /* 0x098 */ u8 _98[0xb8 - 0x98];
    /* 0x0b8 */ u32 _b8;
    /* 0x0bc */ sead::BitFlag16 _bc;
    /* 0x0be */ sead::BitFlag8 mDisabledAttributesMaybe;
    /* 0x0bf */ u8 _bf;
    /* 0x0c0 */ u8 _c0;
    /* 0x0c1 */ u8 _c1[0x14c - 0xc1];
    /* 0x14c */ f32 _14c;
    /* 0x150 */ u8 _150[0x180 - 0x150];
    /* 0x180 */ u8 mFireResistantLevel;
    /* 0x181 */ u8 _181;
    /* 0x182 */ u8 _182;
    /* 0x183 */ u8 _183[0x18c - 0x183];
    /* 0x18c */ f32 _18c;
    /* 0x190 */ f32 _190;
    /* 0x194 */ u8 _194[0x19c - 0x194];
    /* 0x19c */ f32 mIceRatioMaybe;
    /* 0x1a0 */ u8 _1a0[0x1b4 - 0x1a0];
    /* 0x1b4 */ f32 _1b4;
    /* 0x1b8 */ f32 mVoltage;
    /* 0x1bc */ f32 _1bc;
};

}  // namespace ksys::act
