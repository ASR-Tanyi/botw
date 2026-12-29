#pragma once

#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Chemical/chmSystemConfig.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Chemical;
}

namespace ksys::chm {

class ElementInstance;
class World;

/// See SystemConfig::Element::type.
// TODO: figure out the names of the other types.
enum class ElementType {
    Fire = 0,
    Water = 1,
    Air = 2,
    Electricity = 3,
    ShockWave = 4,
    _5 = 5,
    IceMagic = 6,
    _7 = 7,
    _8 = 8,
};

/// Implemented by things (e.g. rigid bodies) that affect objects with a chemical element.
class ElementBase {
    SEAD_RTTI_BASE(ElementBase)
public:
    virtual void updatePosition() {}
    virtual void m3() {}
    virtual void m4() {}
    virtual void m5() {}
    virtual const sead::Vector3f& getPosition() const { return sead::Vector3f::zero; }
    virtual f32 m7() const { return 0.0f; }
    virtual void m8() {}
    virtual bool m9() const { return false; }
    virtual bool m10() const { return true; }
    virtual void m11() {}
    virtual void m12() {}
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
    virtual bool m26() const { return true; }
    virtual ~ElementBase();

protected:
    /* 0x08 */ void* _8;
    /* 0x10 */ ElementInstance* mInstance;
};

struct ElementCreateArg {
    // 0x0000007100d8cbb4
    ElementCreateArg();
    virtual ~ElementCreateArg() = default;

    /// See SystemConfig::Element.
    /* 0x08 */ sead::SafeString name;
    /* 0x18 */ u32 id;
    /* 0x20 */ act::Chemical* owner;
    /* 0x28 */ s32 _28;
    /* 0x2c */ sead::Vector3f position;
};
KSYS_CHECK_SIZE_NX150(ElementCreateArg, 0x38);

/// An instance of a chemical element.
class ElementInstance {
public:
    // 0x0000007100d8cbec
    ElementInstance();
    // 0x0000007100d8cc64
    virtual ~ElementInstance();

    // 0x0000007100d8cd24
    bool requestDelete(bool immediately);
    // 0x0000007100d8d1e0
    const sead::Vector3f& getPosition() const;

    const SystemConfig::Element* getConfig() const { return mConfig; }
    ElementBase* getElement() const { return mElement; }
    const sead::BitFlag16& getFlags() const { return mFlags; }
    act::Chemical* getOwner() const { return mOwner; }
    ElementType getType() const { return ElementType(mConfig->type.ref()); }
    const sead::Vector3f& getDirection() const { return mDirection; }

    u8 getFireLevel() const { return mFireLevel; }
    u8 getAirLevel() const { return mAirLevel; }
    void setAirLevel(u8 level) { mAirLevel = level; }
    f32 getTemperature() const { return mTemperature; }
    f32 getWindSpeed() const { return mWindSpeed; }
    void setElectricCharge(f32 charge) { mElectricCharge = charge; }
    s32 get78() const { return _78; }
    u32 getId() const { return mId; }

private:
    /* 0x08 */ const SystemConfig::Element* mConfig;
    /* 0x10 */ ElementBase* mElement;
    /* 0x18 */ sead::BitFlag16 mFlags;
    /* 0x1a */ u8 mFireLevel;
    /* 0x1b */ u8 mAirLevel;
    /* 0x1c */ sead::Vector3f mDirection;
    /* 0x28 */ f32 _28;
    /* 0x2c */ f32 mLifeFrames;
    /* 0x30 */ f32 mTemperature;
    /* 0x34 */ f32 mWettingRate;
    /* 0x38 */ f32 _38;
    /* 0x3c */ f32 mWindSpeed;
    /* 0x40 */ f32 mElectricCharge;
    /* 0x44 */ f32 mShockWaveSpeed;
    /* 0x48 */ sead::Vector3f _48;
    /* 0x54 */ f32 _54;
    /* 0x58 */ sead::BitFlag8 _58;
    /* 0x5c */ f32 _5c;
    /* 0x60 */ f32 _60;
    /* 0x64 */ sead::Vector3f _64;
    /* 0x70 */ f32 _70;
    /* 0x74 */ f32 _74;
    /* 0x78 */ s32 _78;
    /* 0x80 */ act::Chemical* mOwner;
    /* 0x88 */ World* mWorld;
    /* 0x90 */ u32 mId;
    /* 0x94 */ u32 _94;
    /* 0x98 */ s32 _98;
};
KSYS_CHECK_SIZE_NX150(ElementInstance, 0xa0);

}  // namespace ksys::chm
