#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Chemical/chmChemicalStateAccum.h"
#include "KingSystem/Chemical/chmElementInstance.h"
#include "KingSystem/Chemical/chmEnvInfo.h"
#include "KingSystem/Chemical/chmObjectHolder.h"
#include "KingSystem/Chemical/chmRoot.h"
#include "KingSystem/Chemical/chmShape.h"
#include "KingSystem/Chemical/chmSystem.h"
#include "KingSystem/Chemical/chmSystemConfig.h"
#include "KingSystem/Chemical/chmWorld.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class RigidBody;
}

namespace ksys::act {

class Actor;

/// An object that reacts to chemical elements (fire, water, electricity...).
// This is most likely ksys::chm::Object.
class Chemical {
public:
    // These are the names that are used by the debug display.
    enum State : u8 {
        Neutral = 0,
        Frozen = 1,
        Burn = 2,
        BurnOut = 3,
        Explosion = 4,
        Destroy = 5,
        IceMagic = 6,
        BFFailure = 7,
    };

    Chemical();
    virtual ~Chemical();

    void init(const chm::IShape* shape, chm::ObjectHolder* holder);
    void allocStateBuffer(sead::Heap* heap);
    bool finalize();
    void removeFromWorld();
    void resetAll();
    bool addToWorld(chm::World* world);
    void requestRemoveFromWorld();
    void onWorldChanged(chm::World* world, bool removed);
    void updateAddedState();
    void updateState(bool notify_holder);
    void removeElements();
    void updatePhysicalProperties();
    void removeFire();
    void explode();
    bool isAnimal() const;

    void sub_7100D91098(bool on);

    bool isLightningStrikeTarget() const;
    sead::Vector3f getPositionMaybe() const;
    bool isOnFire() const { return _b8 & 4; }
    bool isFlag10Set() const { return _b8 & 0x10; }
    s32 sub_7100D914C0() const;
    bool sub_7100D91508() const;
    u8 getFireResistantLevel() const { return mFireProofLevel; }
    u8 getC0() const { return mState; }
    bool checkFlagsBC(u16 mask) const { return _bc.isOn(mask); }
    /// The direction of the wind that is blowing on the actor?
    const sead::Vector3f& get12c() const { return _12c; }
    bool isFlag2Set() const { return _8.isOn(2); }
    chm::ObjectHolder* getHolder() const { return mHolder; }
    void set190(f32 value) { mWetRatio = value; }
    void setFlag800000(bool on) {
        _c = on ? _c.getDirect() | 0x800000 : _c.getDirect() & ~0x800000;
    }
    sead::BitFlag32& getFlagsC() { return _c; }
    bool isFlag40Set() const { return _b8 & 0x40; }
    chm::ElementInstance* getHeatSource() const { return mStateAccum.getState()->fire; }
    s32 getHeatLevelMaybe() const {
        const auto* state = mStateAccum.getState();
        return sead::Mathi::max(state->fire_level1, state->fire_level2);
    }
    f32 getVoltage() const { return mVoltage; }
    f32 getRadius() const { return mRadius; }
    bool isAttribute8000Enabled() const { return _bf.isOff(2) && hasMaterialAttribute(0x8000); }

    void set14c(f32 value) { _14c = value; }
    f32 getIceRatioMaybe() const { return mIceRatio; }

    bool isIgnitable() const {
        return hasMaterialAttribute(1) && mDisabledAttributesMaybe.isOff(1);
    }
    bool isElectrifiable() const {
        return hasMaterialAttributes(0x88) && mDisabledAttributesMaybe.isOff(4);
    }
    bool isElectrifiable2() const {
        return hasMaterialAttributes(0x108) && mDisabledAttributesMaybe.isOff(4);
    }
    bool isConductiveMaybe() const {
        return hasMaterialAttribute(8) && mDisabledAttributesMaybe.isOff(4);
    }
    bool sub_7100D91080() const;
    void sub_7100D91158(bool on);
    f32 getTemperatureMaybe() const;
    void sub_7100D8EEE0();
    void freeze();
    void resetVoltageMaybe();
    void ignite(bool a1, s32 fire_level, bool a3, bool update_state, bool a5);
    void sub_7100D90B78();
    void setIgniteDisabledMaybe(bool disabled);
    void setFreezeDisabledMaybe(bool disabled);
    void sub_7100D8EAB4(s32 x);
    void setElectricityDisabledMaybe(bool disabled);
    void sub_7100D90E40(bool on);
    void sub_7100D90F60(bool on);
    f32 sub_7100D945AC() const;
    f32 sub_7100D945BC(f32 a1, f32 a2, f32 a3);
    s32 get182() const { return mFireLevel; }
    f32 get1bc() const { return mCurrent; }
    void set1b4(f32 value) { mCharge = value; }
    f32 getWetRatioMaybe() const { return _c.isOn(0x1000000) ? 0.0f : mWetRatio; }
    f32 getEnvWetRatioMaybe() const { return _c.isOn(0x1000000) ? 0.0f : mEnvWetRatio; }
    /// Returns the wind that is blowing on the object.
    sead::Vector3f getWindMaybe() const { return _c.isOn(0x1000000) ? sead::Vector3f::zero : _f0; }
    bool isFlag200Set() const { return _b8 & 0x200; }
    void setPowerEnabledMaybe(bool enabled);
    void setVoltage(f32 voltage);

    void sub_7100D90ED0(bool on);
    void sub_7100D90FF0(bool on);
    bool sub_7100D9108C() const;
    /// @return a value between 0 and 1.
    f32 getIgnitionProgress() const;
    f32 getBurnRatioMaybe() const;
    s32 getFireLevel() const;
    void setBurnTime(f32 time);
    bool sub_7100D913A8() const;
    /// @return whether electricity can be transferred from the other object.
    bool isElectrifiableBy(const Chemical* other) const;
    void getMtx(sead::Matrix34f* mtx) const;
    bool isLightningTargetMaybe() const;
    void copyState(const Chemical& other);
    bool sub_7100D91898() const;
    /// @param air_type  1 or 2 for warm air, 3 for cool air
    f32 calcEnvTemperature(s32 air_type, s32 air_level) const;
    f32 calcTemperature(s32 air_type, s32 air_level) const;

    // The following functions are called when an element touches the object.
    void applyFire(chm::ElementInstance* element, f32 count, bool force, s32 level, bool from_env);
    void applyAir(chm::ElementInstance* element, f32 count);
    void applyWater(chm::ElementInstance* element, f32 count, f32 depth_maybe,
                    const sead::Vector3f& contact_pos, const sead::Vector3f& direction);
    bool applyElectricity(chm::ElementInstance* element, f32 count);
    bool sub_7100D93B90(chm::ElementInstance* element, f32 count);
    void applyShockWave(chm::ElementInstance* element, f32 count);
    void applyIceMagic(chm::ElementInstance* element, f32 count);
    void sub_7100D94094(chm::ElementInstance* element, f32 count, s32 level);
    void sub_7100D9427C(chm::ElementInstance* element, f32 count);
    /// Overrides the temperature of the environment.
    void setEnvOverride(f32 a, f32 b, f32 ratio, u8 type);
    void sub_7100D944DC();

    bool sub_7100D94628(f32 value);
    bool requestLightningStrikeMaybe(bool force);
    void applyEnvFire(f32 count);
    void sub_7100D94848(f32 count);
    // 0x0000007100d948d0
    void sub_7100D948D0(f32 count);
    void updateFromEnv();
    void sub_7100D9784C(s32 x);

    const chm::IShape* getShape() const { return mShape; }
    u32 getId() const { return mId; }
    chm::World* getWorld() const { return mWorld; }

private:
    friend class chm::ChemicalStateAccum;
    friend class chm::ElementInstance;
    friend class chm::World;

    bool hasMaterialAttribute(u32 mask) const { return mMaterial->attribute.ref() & mask; }
    bool hasMaterialAttributes(u32 mask) const {
        return (mMaterial->attribute.ref() & mask) == mask;
    }

    void notifyDebugMaybe() const {
        if (mWorld->isDebugTargetMaybe(this))
            chm::System::notifyDebugMaybe(this);
    }

    static void removeElement(chm::ElementInstance*& element, bool immediately) {
        if (element) {
            element->requestDelete(immediately);
            element = nullptr;
        }
    }

    bool isElectricSword() const;
    void burnOut();
    void addIceMeltRatioForFire(s32 level);
    f32 calcAirTemperature(chm::ElementInstance* element, const sead::Vector3f& pos,
                           const chm::EnvInfo* env_info) const;

    f32 getMaxIgnitionCount() const {
        return hasMaterialAttribute(0x10000) ? mWorld->getCharacterIgnitionCount() :
                                               mWorld->getObjectIgnitionCount();
    }

    void resetEnvOverride() {
        _c8 = 0.0f;
        _cc = 0.0f;
        mEnvOverrideRatio = 0.0f;
        mEnvOverrideType = 0;
    }

    void resetMotion() {
        _d8.set(0, 0, 0);
        _e4.set(0, 0, 0);
        _f0.set(0, 0, 0);
        _fc.set(0, 0, 0);
        _108.set(0, 0, 0);
        _114.set(0, 0, 0);
        _120.set(0, 0, 0);
    }

    /// Checks whether an element can affect this object.
    bool canBeAffectedBy(const chm::ElementInstance* element) const;

    sead::Vector3f getPosition() const {
        if (mHolder)
            return mHolder->getPosition();
        return sead::Vector3f::zero;
    }

    /* 0x008 */ sead::BitFlag8 _8;
    /* 0x00c */ sead::BitFlag32 _c;
    /* 0x010 */ u32 mId = 0;
    /* 0x018 */ chm::ObjectHolder* mHolder = nullptr;
    /* 0x020 */ const chm::SystemConfig::Material* mMaterial = nullptr;
    /* 0x028 */ const chm::IShape* mShape = nullptr;
    /* 0x030 */ f32 _30 = 0.0f;
    /* 0x034 */ f32 mRadius = 0.0f;
    /* 0x038 */ f32 mCrossSectionArea = 0.0f;
    /* 0x03c */ f32 mSurfaceArea = 0.0f;
    /* 0x040 */ f32 mVolume = 0.0f;
    /* 0x044 */ f32 mOccupiedVolume = 0.0f;
    /* 0x048 */ f32 mHeatCapacity = 0.0f;
    /* 0x04c */ f32 mSurfaceHeatCapacity = 0.0f;
    /* 0x050 */ f32 mMaxWaterMass = 0.0f;
    /* 0x054 */ f32 mBurnTimeOverride = 0.0f;
    /* 0x058 */ f32 mCapacitance = 0.0f;
    /* 0x05c */ f32 mResistance = 0.0f;
    /* 0x060 */ chm::World* mWorld = nullptr;
    /* 0x068 */ chm::EnvInfo* mEnvInfo = nullptr;
    /* 0x070 */ chm::ChemicalStateAccum mStateAccum;
    /* 0x0b8 */ u32 _b8 = 0;
    /* 0x0bc */ sead::BitFlag16 _bc;
    /* 0x0be */ sead::BitFlag8 mDisabledAttributesMaybe;
    /* 0x0bf */ sead::BitFlag8 _bf;
    /* 0x0c0 */ u8 mState = Neutral;
    /* 0x0c1 */ u8 mNextState = Neutral;
    /* 0x0c2 */ u8 mPrevState = Neutral;
    /* 0x0c3 */ u8 mStateFrames = 0;
    /* 0x0c4 */ f32 _c4 = 1.0f;
    /* 0x0c8 */ f32 _c8 = 0.0f;
    /* 0x0cc */ f32 _cc = 0.0f;
    /* 0x0d0 */ f32 mEnvOverrideRatio = 0.0f;
    /* 0x0d4 */ u8 mEnvOverrideType = 0;
    /* 0x0d5 */ u8 mAirLevel = 1;
    /* 0x0d8 */ sead::Vector3f _d8 = sead::Vector3f::zero;
    /* 0x0e4 */ sead::Vector3f _e4;
    /* 0x0f0 */ sead::Vector3f _f0;
    /* 0x0fc */ sead::Vector3f _fc;
    /* 0x108 */ sead::Vector3f _108{0, 0, 0};
    /* 0x114 */ sead::Vector3f _114{0, 0, 0};
    /* 0x120 */ sead::Vector3f _120 = sead::Vector3f::zero;
    /* 0x12c */ sead::Vector3f _12c = sead::Vector3f::zero;
    /* 0x138 */ u32 _138 = 0;
    /* 0x13c */ f32 _13c = 0.0f;
    /* 0x140 */ sead::Vector3f _140 = sead::Vector3f::zero;
    /* 0x14c */ f32 _14c = 1.0f;
    /* 0x150 */ f32 _150 = 1.0f;
    /* 0x154 */ f32 _154 = 0.0f;
    /* 0x158 */ sead::Vector3f _158 = sead::Vector3f::zero;
    /* 0x164 */ f32 mMaxAirTemperatureDiff = 0.0f;
    /* 0x168 */ f32 mMinAirTemperatureDiff = 0.0f;
    /* 0x16c */ f32 mEnvTemperature = 0.0f;
    /* 0x170 */ f32 mOuterTemperature = 0.0f;
    /* 0x174 */ f32 mTemperature = 30.0f;
    /* 0x178 */ f32 _178 = 30.0f;
    /* 0x17c */ f32 _17c = 30.0f;
    /* 0x180 */ u8 mFireProofLevel = 0;
    /* 0x181 */ u8 _181 = 0;
    /* 0x182 */ u8 mFireLevel = 2;
    /* 0x184 */ f32 mBurnTime = 0.0f;
    /* 0x188 */ f32 mIgnitionCount = 0.0f;
    /* 0x18c */ f32 mEnvWetRatio = 0.0f;
    /* 0x190 */ f32 mWetRatio = 0.0f;
    /* 0x194 */ f32 mWaterMass = 0.0f;
    /* 0x198 */ f32 mIceMass = 0.0f;
    /* 0x19c */ f32 mIceRatio = 0.0f;
    /* 0x1a0 */ f32 _1a0 = 0.0f;
    /* 0x1a4 */ u8 mElectricityLevel = 0xff;
    /* 0x1a8 */ u32 mChargeId = 0;
    /* 0x1ac */ u32 _1ac = 0;
    /* 0x1b0 */ u32 mChargeSourceId = 0;
    /* 0x1b4 */ f32 mCharge = 0.0f;
    /* 0x1b8 */ f32 mVoltage = 0.0f;
    /* 0x1bc */ f32 mCurrent = 0.0f;
    /* 0x1c0 */ u32 mLightningId = 0;
    /* 0x1c4 */ f32 _1c4 = 0.0f;
    /* 0x1c8 */ chm::ElementInstance* mFire = nullptr;
    /* 0x1d0 */ chm::ElementInstance* mFireWarmAir = nullptr;
    /* 0x1d8 */ chm::ElementInstance* mExplosion0 = nullptr;
    /* 0x1e0 */ chm::ElementInstance* mExplosion1 = nullptr;
    /* 0x1e8 */ chm::ElementInstance* mElectricity = nullptr;
    /* 0x1f0 */ chm::ElementInstance* _1f0 = nullptr;
    /* 0x1f8 */ chm::ElementInstance* _1f8 = nullptr;
    /* 0x200 */ chm::ElementInstance* mIceMagic = nullptr;
    /* 0x208 */ chm::ElementInstance* mLightningShockWave = nullptr;
    /* 0x210 */ chm::ElementInstance* mLightningFire = nullptr;
    /* 0x218 */ chm::ElementInstance* mWarmAir = nullptr;
    /* 0x220 */ chm::ElementInstance* mCoolAir = nullptr;
    /* 0x228 */ f32 _228;
    /* 0x22c */ f32 _22c;
    /* 0x230 */ f32 _230 = 0.0f;
};
KSYS_CHECK_SIZE_NX150(Chemical, 0x238);

}  // namespace ksys::act

namespace ksys::chm {

/// A chemical object that belongs to an actor.
// TODO: incomplete
class Body : public ObjectHolder {
public:
    act::Chemical* getObject() { return &mObject; }
    bool isRigidAttribute4Set() const { return mRoot->isRigidAttribute4Set(mIdx); }
    bool isRigidAttribute6Or14Set() const { return mRoot->isRigidAttribute6Or14Set(mIdx); }

private:
    /* 0x008 */ act::Actor* mActor;
    u8 _10[0x18 - 0x10];
    /* 0x018 */ const IRoot* mRoot;
    u8 _20[0x40 - 0x20];
    /* 0x040 */ act::Chemical mObject;
    u8 _278[0x288 - 0x278];
    /* 0x288 */ s32 mIdx;
    u8 _28c[0x2d8 - 0x28c];
};
KSYS_CHECK_SIZE_NX150(Body, 0x2d8);

/// The chemical objects of an actor.
// TODO: incomplete
class ObjectSet {
public:
    virtual ~ObjectSet();

    s32 getNumObjects() const { return mBodies.size() + mNumExtraObjects; }
    s32 getNumExtraObjects() const { return mNumExtraObjects; }
    s32 get68() const { return _68; }

    Body* getBody(s32 idx);
    act::Chemical* getObject(s32 idx);
    // 0x0000007100e398dc
    void sub_7100E398DC();
    // 0x0000007100e37788
    act::Chemical* sub_7100E37788(s32 idx);
    act::Chemical* sub_7100E380FC(s32 idx);
    // 0x0000007100e381dc
    act::Chemical* sub_7100E381DC(const sead::SafeString& name);
    act::Chemical* sub_7100E3816C(s32 idx);
    // 0x0000007100e382c4
    s32 sub_7100E382C4(phys::RigidBody* body);
    /// Checks the state of every object that has rigid attribute 4.
    // TODO: figure out what the attribute is.
    bool isBurntOutMaybe();

private:
    /* 0x08 */ sead::CriticalSection mCS;
    u8 _48[0x58 - 0x48];
    /* 0x58 */ sead::Buffer<Body> mBodies;
    /* 0x68 */ s32 _68;
    /* 0x70 */ sead::Buffer<Body> mExtraBodies;
    /* 0x80 */ s32 mNumExtraObjects;
};

}  // namespace ksys::chm
