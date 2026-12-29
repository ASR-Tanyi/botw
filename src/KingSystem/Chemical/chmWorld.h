#pragma once

#include <basis/seadTypes.h>
#include <prim/seadBitFlag.h>

namespace ksys::act {
class Chemical;
}

namespace ksys::chm {

struct ElementCreateArg;
class ElementInstance;

// TODO: incomplete
class World {
public:
    // 0x0000007100d99fd0
    f32 getHeatTransferSpeedRate() const;
    // 0x0000007100d99fdc
    f32 getFireHeatTransferSpeedRate() const;
    // 0x0000007100d9a01c
    f32 getPlayerFireMargin() const;
    // 0x0000007100d9a068
    f32 sub_7100D9A068() const;
    // 0x0000007100d9a0dc
    f32 getIceMeltRatioWarmAir() const;
    // 0x0000007100d9a0ec
    f32 getIceMeltRatioFire() const;
    // 0x0000007100d9a0fc
    f32 getIceMeltRatioFire2() const;
    // 0x0000007100d9a17c
    f32 getCharacterIgnitionCount() const;
    // 0x0000007100d9a18c
    f32 getObjectIgnitionCount() const;
    // 0x0000007100d9a1c4
    s32 getFireLevelMaybe() const;

    // 0x0000007100d9ace0
    ElementInstance* createElement(const ElementCreateArg& arg);
    /// Requests the object to be added to this world.
    // 0x0000007100d9b078
    bool requestAddObject(act::Chemical* object);
    // 0x0000007100d9b158
    void removeObject(act::Chemical* object);
    // 0x0000007100d9cb54
    bool isDebugTargetMaybe(const act::Chemical* object) const;

    const sead::BitFlag32& getFlags() const { return mFlags; }
    act::Chemical* getLightningStrikeTarget() const { return mLightningStrikeTarget; }
    bool isLightningStrikeEnabled() const { return mLightningStrikeEnabled; }

private:
    u8 _0[0xc8];
    /* 0x0c8 */ sead::BitFlag32 mFlags;
    u8 _cc[0x198 - 0xcc];
    /* 0x198 */ bool mLightningStrikeEnabled;
    u8 _199[0x1b0 - 0x199];
    /* 0x1b0 */ act::Chemical* mLightningStrikeTarget;
};

}  // namespace ksys::chm
