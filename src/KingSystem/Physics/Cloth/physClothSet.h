#pragma once

#include <container/seadBuffer.h>
#include <hostio/seadHostIONode.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>

namespace gsys {
class Model;
}

namespace sead {
class DirectResource;
class Heap;
}  // namespace sead

namespace ksys::phys {

struct ClothSetParam;

// TODO: incomplete
class ClothSet : public sead::hostio::Node {
public:
    virtual ~ClothSet();

    /// Returns null if the cloth set cannot be created.
    // 0x0000007101217f24
    static ClothSet* make(const sead::SafeString& name, gsys::Model* model,
                          sead::DirectResource* res, const ClothSetParam* param, sead::Heap* heap,
                          const sead::SafeString& a5);
    // 0x0000007101218588
    static void destroy(ClothSet* set);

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

    // 0x0000007101218a90
    void sub_7101218A90();

    Cloth& getCloth(s32 idx) { return mCloths[idx]; }
    bool hasClothWithFlag4() const {
        for (s32 i = 0, n = mCloths.size(); i < n; ++i) {
            if (mCloths[i]._18 & 4)
                return true;
        }
        return false;
    }
    void setFlag8000(bool on) { mFlags.change(0x8000, on); }
    void set64(const sead::Vector3f& value) { _64 = value; }

private:
    u8 _8[0x18 - 0x8];
    /* 0x18 */ sead::Buffer<Cloth> mCloths;
    u8 _28[0x64 - 0x28];
    sead::Vector3f _64;
    /* 0x70 */ sead::BitFlag32 mFlags;
};

}  // namespace ksys::phys
