#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>

namespace gsys {

enum class MaterialAnmType;

template <typename Type>
struct AnimationAccessKey {
    bool isValid() const { return _0 != -1 && _2 != -1; }

    s16 _0 = -1;
    s16 _2 = -1;
};

// TODO: incomplete
class ModelAnimation {
public:
    struct MaterialAnm {
        AnimationAccessKey<MaterialAnmType> key;
        u8 _4[0x30 - 0x4];
    };

    void setMaterialAnmFrame(int idx, float frame);

    const sead::Buffer<MaterialAnm>& getMaterialAnms() const { return mMaterialAnms; }

private:
    u8 _0[0x50];
    /* 0x50 */ sead::Buffer<MaterialAnm> mMaterialAnms;
};

}  // namespace gsys
