/**
 * @file ui2d_ShaderInfo.h
 * @brief Shaders that can be used by materials.
 */

#pragma once

#include <basis/seadTypes.h>
#include <nn/gfx/gfx_Device.h>
#include <nn/gfx/gfx_MemoryPool.h>
#include <nn/util/util_IntrusiveList.h>

namespace nn::ui2d {

class ShaderInfo;

/// Owns shaders that can be found by their names.
class ShaderContainer {
public:
    ~ShaderContainer();

    void Finalize(gfx::Device* device);
    ShaderInfo* RegisterShader(const char* name, bool is_own);
    const ShaderInfo* FindShaderByName(const char* name) const;

private:
    // TODO: figure out the type of the items.
    util::IntrusiveListNode m_Shaders;
};
static_assert(sizeof(ShaderContainer) == 0x10);

/// @param shader  A shader file (bnsh).
/// @param variation_table  The variation table of an archive shader (bushvt) or null.
void LoadArchiveShader(ShaderInfo* info, gfx::Device* device, void* shader,
                       const void* variation_table, gfx::TMemoryPool<gfx::DefaultApi>* pool,
                       ptrdiff_t pool_offset, size_t pool_size);

/// Splits the name of a shader that is part of an archive shader.
/// @return whether the name belongs to an archive shader.
bool ConvertArchiveShaderNameToBlends(s32* primary, s32* secondary, const char* name);

/// @return -1 if there is no such variation.
s32 SearchShaderVariationIndexFromTable(const void* variation_table, s32 primary, s32 secondary);

}  // namespace nn::ui2d
