#pragma once

#include <heap/seadHeap.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Chemical/chmSystemConfig.h"
#include "KingSystem/Utils/Types.h"

namespace agl {
class DrawContext;
}

namespace ksys::act {
class Chemical;
}

namespace ksys::chm {

struct ElementCreateArg;
class ElementInstance;
class World;

/// See SystemConfig::Element::type.
enum class ElementType {
    Fire = 0,
    Water = 1,
    Air = 2,
    Electricity = 3,
    ShockWave = 4,
    ElectricLeak = 5,
    IceMagic = 6,
    Gust = 7,
    Flint = 8,
};

/// Implemented by things (e.g. rigid bodies) that affect objects with a chemical element.
class ElementBase {
    SEAD_RTTI_BASE(ElementBase)
public:
    explicit ElementBase(sead::Heap* heap) : mHeap(heap) {}

    virtual void updatePosition() {}
    virtual void calc(f32 count) {}
    virtual void setTransform(const sead::Matrix34f& mtx) {}
    virtual void getTransform(sead::Matrix34f* mtx) const {}
    virtual const sead::Vector3f& getPosition() const { return sead::Vector3f::zero; }
    virtual f32 m7() const { return 0.0f; }
    virtual void preCalc() {}
    /// @return whether the element is still updated when chemistry is paused.
    virtual bool m9() const { return false; }
    virtual bool m10() const { return true; }
    virtual void updateDebugColor(s32 idx) {}
    virtual void m12(s32 idx) {}
    /// @param[out] rate  How much of the element reaches the position.
    virtual f32 getTemperature(f32* rate, const sead::Vector3f& pos,
                               const act::Chemical* object) const;
    virtual f32 getWind(sead::Vector3f* direction, const sead::Vector3f& pos,
                        const act::Chemical* object) const;
    virtual f32 getShockWave(sead::Vector3f* direction, const sead::Vector3f& pos,
                             const act::Chemical* object, f32 radius) const;
    virtual f32 m16(const act::Chemical* object) const;
    virtual f32 getWettingRate() const;
    virtual bool m18() const { return false; }
    virtual f32 m19(const act::Chemical* object) const { return 1.0f; }
    virtual f32 m20(const act::Chemical* object) const { return 1.0f; }
    virtual f32 getDistanceMaybe(const act::Chemical* object) const { return 1.0f; }
    virtual f32 m22() const { return 1.0f; }
    virtual f32 m23() const { return 1.0f; }
    virtual f32 m24() const { return 1.0f; }
    virtual s32 m25() const;
    virtual s32 m26() const { return 1; }
    virtual ~ElementBase() { mHeap->destroy(); }
    /// Called after the instance has been created.
    virtual bool init(const ElementCreateArg& arg, sead::Heap* heap) = 0;
    /// Called when the lifetime of the element ends.
    virtual void onExpired() {}
    /// Called when the instance is requested to be deleted.
    /// @return whether the instance can be deleted immediately
    virtual bool requestDelete() { return false; }
    virtual void onDelete() {}
    virtual void m33(bool a1, bool a2, bool a3) = 0;
    /// Called when the element is linked to its instance.
    virtual void onInstanceSet() {}

    /// Creates an instance and adds it to the world.
    void emit(const ElementCreateArg& arg, World* world);
    void resetInstance();
    void setInstance(ElementInstance* instance);

    ElementInstance* getInstance() const { return mInstance; }

protected:
    /* 0x08 */ sead::Heap* mHeap;
    /* 0x10 */ ElementInstance* mInstance = nullptr;
};

struct ElementCreateArg {
    ElementCreateArg();
    virtual ~ElementCreateArg() = default;

    /// See SystemConfig::Element.
    /* 0x08 */ sead::SafeString name = "unknown";
    /* 0x18 */ u32 id = 0;
    /* 0x20 */ act::Chemical* owner = nullptr;
    /* 0x28 */ s32 _28 = 0;
    /* 0x2c */ sead::Vector3f position{0, 0, 0};
};
KSYS_CHECK_SIZE_NX150(ElementCreateArg, 0x38);

/// An instance of a chemical element.
class ElementInstance {
public:
    ElementInstance();
    virtual ~ElementInstance();

    void init(const ElementCreateArg& arg, World* world);
    bool requestDelete(bool immediately);
    void setElement(ElementBase* element);
    void resetElement();
    /// Marks the instance as expired.
    void expire();
    // 0x0000007100d8cfac
    void onDelete();

    const sead::Vector3f& getPosition() const;
    void updatePosition();
    void calc(f32 count);
    /// Called when another element touches this element.
    void applyElement(ElementInstance* other, f32 count);
    /// Applies this element to an object.
    void applyTo(act::Chemical* object, f32 count, bool force, bool a4, bool force_fire,
                 const sead::Vector3f& contact_pos, const sead::Vector3f& direction);

    void updateDebugColor(s32 idx);
    void drawDebug(agl::DrawContext* context, s32 idx, f32 scale);
    void printStatus(s32 idx);
    void printStatus(sead::BufferedSafeString* str) const;

    const SystemConfig::Element* getConfig() const { return mConfig; }
    ElementBase* getElement() const { return mElement; }
    const sead::BitFlag16& getFlags() const { return mFlags; }
    act::Chemical* getOwner() const { return mOwner; }
    ElementType getType() const { return ElementType(mConfig->type.ref()); }
    const sead::Vector3f& getDirection() const { return mDirection; }

    sead::Vector3f getCachedPosition() const { return _48; }

    u8 getFireLevel() const { return mFireLevel; }
    u8 getAirLevel() const { return mAirLevel; }
    void setAirLevel(u8 level) { mAirLevel = level; }
    f32 getTemperature() const { return mTemperature; }
    f32 getWettingRate() const { return mWettingRate; }
    f32 getWindSpeed() const { return mWindSpeed; }
    f32 getShockWaveSpeed() const { return mShockWaveSpeed; }
    void setFireLevel(u8 level) { mFireLevel = level; }
    void setWindSpeed(f32 speed) { mWindSpeed = speed; }
    void setDirection(const sead::Vector3f& direction) { mDirection = direction; }
    void setFlag100() { mFlags.set(0x100); }
    void setElectricCharge(f32 charge) { mElectricCharge = charge; }
    s32 get78() const { return _78; }
    u32 getId() const { return mId; }

private:
    friend class Element;
    friend class ElementFollowBody;
    friend class World;

    void notifyDebugMaybe() const;

    void resetAccumulators() {
        _58.makeAllZero();
        _5c = 0.0f;
        _60 = 0.0f;
        _64 = sead::Vector3f::zero;
        _70 = sead::Mathf::maxNumber();
        _74 = sead::Mathf::minNumber();
    }

    /* 0x08 */ const SystemConfig::Element* mConfig = nullptr;
    /* 0x10 */ ElementBase* mElement = nullptr;
    /* 0x18 */ sead::BitFlag16 mFlags;
    /* 0x1a */ u8 mFireLevel = 0;
    /* 0x1b */ u8 mAirLevel = 0;
    /* 0x1c */ sead::Vector3f mDirection = sead::Vector3f::ex;
    /* 0x28 */ f32 _28 = 0.0f;
    /* 0x2c */ f32 mLifeFrames = 0.0f;
    /* 0x30 */ f32 mTemperature = 0.0f;
    /* 0x34 */ f32 mWettingRate = 0.0f;
    /* 0x38 */ f32 _38 = 0.0f;
    /* 0x3c */ f32 mWindSpeed = 0.0f;
    /* 0x40 */ f32 mElectricCharge = 0.0f;
    /* 0x44 */ f32 mShockWaveSpeed = 0.0f;
    /* 0x48 */ sead::Vector3f _48 = sead::Vector3f::zero;
    /* 0x54 */ f32 _54 = 0.0f;
    /* 0x58 */ sead::BitFlag8 _58;
    /* 0x5c */ f32 _5c = 0.0f;
    /* 0x60 */ f32 _60 = 0.0f;
    /* 0x64 */ sead::Vector3f _64{0, 0, 0};
    /* 0x70 */ f32 _70 = 0.0f;
    /* 0x74 */ f32 _74 = 0.0f;
    /* 0x78 */ s32 _78 = 0;
    /* 0x80 */ act::Chemical* mOwner = nullptr;
    /* 0x88 */ World* mWorld = nullptr;
    /* 0x90 */ u32 mId = 0;
    /* 0x94 */ u32 _94 = 0;
    /* 0x98 */ s32 _98 = 0;
};
KSYS_CHECK_SIZE_NX150(ElementInstance, 0xa0);

inline void ElementBase::resetInstance() {
    if (mInstance) {
        auto* instance = mInstance;
        mInstance = nullptr;
        instance->resetElement();
    }
}

inline void ElementBase::setInstance(ElementInstance* instance) {
    if (mInstance)
        return;

    mInstance = instance;
    instance->setElement(this);
    onInstanceSet();
}

}  // namespace ksys::chm
