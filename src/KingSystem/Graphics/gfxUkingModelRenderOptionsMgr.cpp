#include "KingSystem/Graphics/gfxUkingModelRenderOptionsMgr.h"
#include <gsys/gsysModel.h>
#include <gsys/gsysModelAccessKey.h>
#include <gsys/gsysModelNW.h>
#include <gsys/gsysModelRenderUnit.h>
#include <gsys/gsysModelUnit.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace ksys::gfx {

static void setMaterialParam(gsys::ModelUnit* unit, const char* name, f32 value) {
    const s32 num = unit->getMaterialNum();
    for (s32 i = 0; i < num; ++i) {
        const sead::SafeString param_name = name;
        const s32 idx = unit->searchMaterialParamIndex(i, param_name);
        if (idx != -1)
            unit->setMaterialParamF32(i, idx, value);
    }
}

static void setMaterialParam(gsys::Model* model, const char* name, f32 value) {
    for (s32 i = 0; i < model->getUnits().size(); ++i)
        setMaterialParam(model->getUnits().unsafeAt(i)->mModelUnit, name, value);
}

void UkingModelRenderOptionsMgr::sub_7100F1D638(gsys::Model* model, f32 a2, f32 a3) {
    for (s32 i = 0; i < model->getUnits().size(); ++i)
        sub_7100F1D6BC(model->getUnits().unsafeAt(i)->mModelUnit, a2, a3);
}

void UkingModelRenderOptionsMgr::sub_7100F1D6BC(gsys::ModelUnit* unit, f32 a2, f32 a3) {
    auto* data = static_cast<ModelRenderData*>(unit->getUserData());
    if (!data)
        return;
    data->_38 = a2;
    data->_3c = a3;
    data->flags.set(1);
    sub_7100F1C538(unit);
}

void UkingModelRenderOptionsMgr::setOpacity(gsys::Model* model, f32 opacity, bool x) {
    if (mFlags.isOn(8))
        return;
    for (s32 i = 0; i < model->getUnits().size(); ++i)
        setOpacity(model->getUnits().unsafeAt(i)->mModelUnit, opacity, x);
}

void UkingModelRenderOptionsMgr::setOpacity(gsys::ModelUnit* unit, f32 opacity, bool x) {
    const auto* data = static_cast<ModelRenderData*>(unit->getUserData());
    if (data && data->flags.isOn(2))
        return;

    const s32 num = unit->getMaterialNum();
    for (s32 i = 0; i < num; ++i)
        setMaterialOpacity(unit, i, opacity, x);
}

void UkingModelRenderOptionsMgr::setMaterialOpacity(gsys::ModelUnit* unit, s32 material_idx,
                                                    f32 opacity, bool x) {
    // The result is unused.
    sead::DynamicCast<gsys::ModelNW>(unit);

    unit->setXluAlpha(sead::Mathf::clamp(opacity, 0.0f, 1.0f), material_idx, -1);
    unit->changeMaterialFlag400000(material_idx, x);
}

void UkingModelRenderOptionsMgr::setShadowAlpha(gsys::Model* model, f32 alpha) {
    setMaterialParam(model, "uk_shadow_alpha", alpha);
}

void UkingModelRenderOptionsMgr::setProcDiscard(gsys::Model* model, f32 value) {
    setMaterialParam(model, "uk_proc_discard", 1.0f - value);
}

void UkingModelRenderOptionsMgr::setDamageColor(gsys::Model* model, const sead::Color4f& color) {
    for (s32 i = 0; i < model->getUnits().size(); ++i) {
        auto* unit = model->getUnits().unsafeAt(i)->mModelUnit;
        const s32 num = unit->getMaterialNum();
        for (s32 j = 0; j < num; ++j) {
            const sead::SafeString param_name = "uk_damage_color";
            const s32 idx = unit->searchMaterialParamIndex(j, param_name);
            if (idx != -1)
                unit->setMaterialParamColor4f(j, idx, color);
        }
    }
}

void UkingModelRenderOptionsMgr::setSpecialEffectB(gsys::Model* model, f32 value) {
    setMaterialParam(model, "uk_special_effect_B", value);
}

void UkingModelRenderOptionsMgr::setTextureArrayIndex(gsys::Model* model, f32 index) {
    for (s32 i = 0; i < model->getUnits().size(); ++i)
        setTextureArrayIndex(model->getUnits().unsafeAt(i)->mModelUnit, index);
}

void UkingModelRenderOptionsMgr::setTextureArrayIndex(gsys::ModelUnit* unit, f32 index) {
    const s32 num = unit->getMaterialNum();
    for (s32 i = 0; i < num; ++i) {
        {
            const sead::SafeString param_name = "texture_array_index0";
            const s32 idx = unit->searchMaterialParamIndex(i, param_name);
            if (idx != -1)
                unit->setMaterialParamF32(i, idx, index);
        }
        {
            const sead::SafeString param_name = "texture_array_index1";
            const s32 idx = unit->searchMaterialParamIndex(i, param_name);
            if (idx != -1)
                unit->setMaterialParamF32(i, idx, index);
        }
        {
            const sead::SafeString param_name = "texture_array_index2";
            const s32 idx = unit->searchMaterialParamIndex(i, param_name);
            if (idx != -1)
                unit->setMaterialParamF32(i, idx, index);
        }
        {
            const sead::SafeString param_name = "texture_array_index3";
            const s32 idx = unit->searchMaterialParamIndex(i, param_name);
            if (idx != -1)
                unit->setMaterialParamF32(i, idx, index);
        }
        {
            const sead::SafeString param_name = "texture_array_index4";
            const s32 idx = unit->searchMaterialParamIndex(i, param_name);
            if (idx != -1)
                unit->setMaterialParamF32(i, idx, index);
        }
        {
            const sead::SafeString param_name = "texture_array_index5";
            const s32 idx = unit->searchMaterialParamIndex(i, param_name);
            if (idx != -1)
                unit->setMaterialParamF32(i, idx, index);
        }
    }
}

void UkingModelRenderOptionsMgr::setMimiclyRatio(gsys::Model* model, f32 a, f32 b) {
    setMaterialParam(model, "uk_mimicly_ratio", a + b * 0.99999);
}

void UkingModelRenderOptionsMgr::setCookRatio(gsys::Model* model, f32 ratio) {
    setMaterialParam(model, "uk_cook_ratio", ratio);
}

void UkingModelRenderOptionsMgr::sub_7100F1E99C(gsys::Model* model) {
    for (s32 i = 0; i < model->getUnits().size(); ++i)
        sub_7100F1E9F0(model->getUnits().unsafeAt(i)->mModelUnit);
}

void UkingModelRenderOptionsMgr::sub_7100F1E9F0(gsys::ModelUnit* unit) {
    unit->getMaterialNum();
}

void UkingModelRenderOptionsMgr::setModelTreeScale(gsys::Model* model, f32 scale) {
    for (s32 i = 0; i < model->getUnits().size(); ++i) {
        auto* unit = model->getUnits().unsafeAt(i)->mModelUnit;
        const s32 num = unit->getMaterialNum();
        for (s32 j = 0; j < num; ++j) {
            const s32 idx = unit->searchMaterialParamIndex(j, "uk_model_tree_scale");
            if (idx != -1)
                unit->setMaterialParamF32(j, idx, scale);
        }
    }
}

void UkingModelRenderOptionsMgr::setChemicalIceRatio(gsys::Model* model, f32 ratio) {
    setMaterialParam(model, "uk_kari_chemical_ice_ratio0", ratio);
}

void UkingModelRenderOptionsMgr::resetWindVtxTransformLieIntensity(gsys::Model* model) {
    for (s32 i = 0; i < model->getUnits().size(); ++i) {
        auto* unit = model->getUnits().unsafeAt(i)->mModelUnit;
        const s32 num = unit->getMaterialNum();
        for (s32 j = 0; j < num; ++j) {
            const s32 idx =
                unit->searchMaterialParamIndex(j, "uking_wind_vtx_transform_lie_intensity");
            if (idx != -1)
                unit->setMaterialParamF32(j, idx, 0.0f);
        }
    }
}

void UkingModelRenderOptionsMgr::sub_7100F1ECE8(gsys::Model* model) {
    for (s32 i = 0; i < model->getUnits().size(); ++i)
        model->getUnits().unsafeAt(i)->mModelUnit->resetAttribute(
            gsys::ModelUnit::Attribute::LodCalculation);
}

void UkingModelRenderOptionsMgr::setDrawTypeMaybe(gsys::Model* model, s32 type) {
    for (s32 i = 0; i < model->getUnits().size(); ++i)
        setDrawTypeMaybe(model->getUnits().unsafeAt(i)->mModelUnit, type);
}

void UkingModelRenderOptionsMgr::setDrawTypeMaybe(gsys::ModelUnit* unit, s32 type) {
    switch (type) {
    case 0:
        unit->setUnkIndex(sub_7100F1EE98());
        unit->enableRenderViewOption(gsys::ModelEnum::RenderViewOption(0), false, -1);
        unit->enableRenderOption(gsys::ModelEnum::RenderOption(2), false);
        for (s32 i = 0; i < unit->getShapeNum(); ++i)
            unit->getModelRenderUnit(i)->setSortPriorityMaybe(2);
        break;
    case 1:
        unit->setUnkIndex(sub_7100F1EEA0());
        for (s32 i = 0; i < unit->getShapeNum(); ++i)
            unit->getModelRenderUnit(i)->setSortPriorityMaybe(0);
        break;
    }
}

s32 UkingModelRenderOptionsMgr::sub_7100F1EE98() const {
    return 0x16;
}

s32 UkingModelRenderOptionsMgr::sub_7100F1EEA0() const {
    return 0;
}

}  // namespace ksys::gfx
