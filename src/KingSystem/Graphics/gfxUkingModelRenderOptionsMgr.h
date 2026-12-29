#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadColor.h>
#include <prim/seadBitFlag.h>
#include "KingSystem/Utils/Types.h"

namespace gsys {
class Model;
class ModelUnit;
}  // namespace gsys

namespace ksys::gfx {

/// Controls how the models of actors are drawn.
// TODO: incomplete
class UkingModelRenderOptionsMgr {
public:
    static UkingModelRenderOptionsMgr* instance() { return sInstance; }

    void sub_7100F1D638(gsys::Model* model, f32 a2, f32 a3);
    void sub_7100F1D6BC(gsys::ModelUnit* unit, f32 a2, f32 a3);

    // 0x0000007100f1c77c
    void sub_7100F1C77C(gsys::Model* model, const void* x);
    // 0x0000007100f1d058
    void sub_7100F1D058(gsys::Model* model, u32 flags);

    void setOpacity(gsys::Model* model, f32 opacity, bool x);
    void setOpacity(gsys::ModelUnit* unit, f32 opacity, bool x);
    void setMaterialOpacity(gsys::ModelUnit* unit, s32 material_idx, f32 opacity, bool x);

    // The names of these functions are based on the names of the material parameters.
    void setShadowAlpha(gsys::Model* model, f32 alpha);
    void setProcDiscard(gsys::Model* model, f32 value);
    void setDamageColor(gsys::Model* model, const sead::Color4f& color);
    // 0x0000007100f1d9b4
    void setSpecialEffectA(gsys::Model* model, f32 value, bool negative);
    void setSpecialEffectB(gsys::Model* model, f32 value);
    void setTextureArrayIndex(gsys::Model* model, f32 index);
    void setTextureArrayIndex(gsys::ModelUnit* unit, f32 index);
    void setMimiclyRatio(gsys::Model* model, f32 a, f32 b);
    void setCookRatio(gsys::Model* model, f32 ratio);
    // This does nothing.
    void sub_7100F1E99C(gsys::Model* model);
    // This does nothing.
    void sub_7100F1E9F0(gsys::ModelUnit* unit);
    void setModelTreeScale(gsys::Model* model, f32 scale);
    void setChemicalIceRatio(gsys::Model* model, f32 ratio);
    void resetWindVtxTransformLieIntensity(gsys::Model* model);

    void sub_7100F1ECE8(gsys::Model* model);
    void setDrawTypeMaybe(gsys::Model* model, s32 type);
    void setDrawTypeMaybe(gsys::ModelUnit* unit, s32 type);

    /// @return 0x16
    s32 sub_7100F1EE98() const;
    /// @return 0
    s32 sub_7100F1EEA0() const;
    // 0x0000007100f1eea8
    bool sub_7100F1EEA8(gsys::ModelUnit* unit);

private:
    /// Stored as the user data of a model unit.
    struct ModelRenderData {
        u8 _0[0x38];
        f32 _38;
        f32 _3c;
        /* 0x40 */ sead::BitFlag32 flags;
        u8 _44[4];
    };
    KSYS_CHECK_SIZE_NX150(ModelRenderData, 0x48);

    // 0x0000007100f1c538
    void sub_7100F1C538(gsys::ModelUnit* unit);

    static UkingModelRenderOptionsMgr* sInstance;

    /* 0x00 */ u8 _0[0x5c];
    /* 0x5c */ sead::BitFlag8 mFlags;
};

}  // namespace ksys::gfx
