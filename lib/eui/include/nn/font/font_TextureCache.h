/**
 * @file font_TextureCache.h
 * @brief Textures that contain the glyphs of scalable fonts.
 */

#pragma once

#include <basis/seadTypes.h>
#include <nn/gfx/gfx_DescriptorSlot.h>
#include <nn/gfx/gfx_Device.h>
#include <nn/gfx/gfx_MemoryPool.h>
#include <nn/gfx/gfx_Texture.h>

namespace nn::font {

class TextureCache {
public:
    using TextureView = gfx::TTextureView<gfx::DefaultApi>;
    using MemoryPool = gfx::TMemoryPool<gfx::DefaultApi>;
    using RegisterTextureViewSlot = bool (*)(gfx::DescriptorSlot* slot, const TextureView& view,
                                             void* user_data);

    struct InitializeArg {
        void SetDefault();

        /* 0x00 */ u32 textureCacheWidth;
        /* 0x04 */ u32 textureCacheHeight;
        /* 0x08 */ void* (*pAllocateFunction)(size_t size, size_t alignment, void* user_data);
        /* 0x10 */ void* pUserDataForAllocateFunction;
        /* 0x18 */ u8 _18[0x4dd0 - 0x18];
    };
    static_assert(sizeof(InitializeArg) == 0x4dd0);

    TextureCache();
    virtual ~TextureCache();

    void Initialize(gfx::Device* device, const InitializeArg& arg, MemoryPool* memory_pool,
                    ptrdiff_t memory_pool_offset, size_t memory_pool_size);
    void RegisterTextureViewToDescriptorPool(RegisterTextureViewSlot callback, void* user_data);

    /// @return whether the glyph was not registered yet.
    bool RegisterGlyph(u32 code, u32 size, u16 font_face, s32 lock_group_idx);
    void UpdateTextureCache();
    void CompleteTextureCache();
    void ResetTextureCache();

private:
    u8 _8[0x1bb8 - 0x8];
};
static_assert(sizeof(TextureCache) == 0x1bb8);

}  // namespace nn::font
