/**
 * @file ui2d_ResourceAccessor.h
 * @brief Interface that provides the resources of layouts.
 */

#pragma once

#include <basis/seadTypes.h>
#include <nn/font/font_Util.h>
#include <nn/gfx/gfx_DescriptorSlot.h>
#include <nn/gfx/gfx_Device.h>
#include <nn/gfx/gfx_Texture.h>

namespace nn::font {
class Font;
}

namespace nn::ui2d {

using TextureView = gfx::TTextureView<gfx::DefaultApi>;

class ResourceTextureInfo;
class ShaderInfo;
class TextureInfo;

class ResourceAccessor {
public:
    NN_RUNTIME_TYPEINFO_BASE()

    using RegisterTextureViewSlot = bool (*)(gfx::DescriptorSlot* slot, const TextureView& view,
                                             void* user_data);
    using UnregisterTextureViewSlot = void (*)(gfx::DescriptorSlot* slot, const TextureView& view,
                                               void* user_data);

    ResourceAccessor();
    virtual ~ResourceAccessor();

    virtual void RegisterTextureViewToDescriptorPool(RegisterTextureViewSlot callback,
                                                     void* user_data) = 0;
    virtual void UnregisterTextureViewFromDescriptorPool(UnregisterTextureViewSlot callback,
                                                         void* user_data) = 0;
    virtual void Finalize(gfx::Device* device);

    virtual void* FindResourceByName(size_t* size, u32 type, const char* name) = 0;
    virtual const void* FindResourceByName(size_t* size, u32 type, const char* name) const {
        return const_cast<ResourceAccessor*>(this)->FindResourceByName(size, type, name);
    }
    virtual void* FindResourceByName(u32 type, const char* name) {
        return FindResourceByName(nullptr, type, name);
    }
    virtual const void* FindResourceByName(u32 type, const char* name) const {
        return FindResourceByName(nullptr, type, name);
    }

    virtual font::Font* AcquireFont(gfx::Device* device, const char* name) = 0;
    virtual const TextureInfo* AcquireTexture(gfx::Device* device, const char* name) = 0;
    virtual const ShaderInfo* AcquireShader(gfx::Device* device, const char* name) = 0;

protected:
    virtual bool LoadTexture(ResourceTextureInfo* info, gfx::Device* device, const char* name) = 0;
    virtual font::Font* LoadFont(gfx::Device* device, const char* name);
    virtual bool LoadShader(ShaderInfo* info, gfx::Device* device, const char* name) = 0;
    virtual void _80() {}
};

}  // namespace nn::ui2d
