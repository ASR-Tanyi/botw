/**
 * @file ui2d_Material.h
 * @brief Colors, textures and shaders of a pane.
 */

#pragma once

#include <basis/seadTypes.h>
#include <nn/util/util_MathTypes.h>

namespace nn::ui2d {

class TextureInfo;

struct TexMap {
    /* 0x00 */ u32 _0;
    /* 0x04 */ u32 _4;
    /* 0x08 */ const TextureInfo* pTextureInfo;
};

class Material {
public:
    virtual ~Material();

    const char* GetName() const { return m_pName; }
    void SetName(const char* name) { m_pName = name; }
    const util::Unorm8x4& GetColor(s32 idx) const { return m_Colors[idx]; }
    u8 GetTexMapCount() const { return m_TexMapCount; }
    TexMap* GetTexMapArray() const { return m_pTexMaps; }

private:
    /* 0x08 */ util::Unorm8x4 m_Colors[2];
    /* 0x10 */ u32 _10;
    /* 0x14 */ u32 m_TexMapCount : 2;
    u32 _14 : 30;
    /* 0x18 */ TexMap* m_pTexMaps;
    /* 0x20 */ void* _20;
    /* 0x28 */ const char* m_pName;
};

}  // namespace nn::ui2d
