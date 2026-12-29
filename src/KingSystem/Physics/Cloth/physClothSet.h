#pragma once

#include <container/seadBuffer.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>

namespace ksys::phys {

// TODO: incomplete
class ClothSet {
public:
    struct Cloth {
        void* _0;
        sead::Buffer<u8[0x20]> _8;
        u8 _18;
        sead::BitFlag8 flags;
        u8 _1a[0x34 - 0x1a];
        f32 wind_scale;
        u8 _38[0x40 - 0x38];

        void setWindScale(f32 scale) {
            if (!flags.isOnBit(2))
                wind_scale = scale;
        }
    };

    /// @return the index of the cloth with the specified name or -1.
    // 0x00000071012193c4
    s32 findCloth(const sead::SafeString& name) const;
    void sub_710121952C(const sead::SafeString& name);
    void sub_71012197E0(const sead::SafeString& name);

    Cloth& getCloth(s32 idx) { return mCloths[idx]; }

private:
    u8 _0[0x18];
    /* 0x18 */ sead::Buffer<Cloth> mCloths;
};

}  // namespace ksys::phys
