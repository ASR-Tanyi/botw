/**
 * @file ui2d_TextureInfo.h
 * @brief Texture that can be used by a material.
 */

#pragma once

#include <basis/seadTypes.h>
#include <nn/font/font_Util.h>
#include <nn/gfx/gfx_DescriptorSlot.h>
#include <nn/gfx/gfx_Device.h>
#include <nn/gfx/gfx_ResTexture.h>
#include <nn/gfx/gfx_Texture.h>

namespace nn::ui2d {

using TextureView = gfx::TTextureView<gfx::DefaultApi>;

struct TexSize {
    TexSize() {}
    TexSize(u16 width, u16 height) : width(width), height(height) {}
    ~TexSize() {}

    u16 width;
    u16 height;
};

namespace detail {

class TextureDescriptorSlot {
public:
    TextureDescriptorSlot() { ResetTextureDescriptorSlot(); }

    gfx::DescriptorSlotData& GetTextureDescriptorSlot() { return m_Slot; }
    const gfx::DescriptorSlotData& GetTextureDescriptorSlot() const { return m_Slot; }
    bool IsTextureDescriptorSlotValid() const { return m_Slot.value != InvalidSlotValue; }
    void ResetTextureDescriptorSlot() { m_Slot.value = InvalidSlotValue; }

private:
    static constexpr u64 InvalidSlotValue = 0xffffffffffffffff;

    gfx::DescriptorSlotData m_Slot;
};

}  // namespace detail

class TextureInfo : public detail::TextureDescriptorSlot {
public:
    NN_RUNTIME_TYPEINFO_BASE()

    virtual ~TextureInfo() {}

    virtual void Finalize(gfx::Device* device) = 0;
    virtual TexSize GetSize() const = 0;
    virtual u32 GetFormat() const = 0;
    virtual bool IsValid() const = 0;
    virtual const TextureView* GetTextureView() const = 0;
    virtual TextureView* GetTextureView() = 0;
};
static_assert(sizeof(TextureInfo) == 0x10);

/// A texture that is created at runtime. (The name is unofficial.)
class PlacementTextureInfo : public TextureInfo {
public:
    NN_RUNTIME_TYPEINFO(TextureInfo)

    PlacementTextureInfo() {
        m_Size.width = 0;
        m_Size.height = 0;
    }

    void SetSize(u16 width, u16 height) {
        m_Size.width = width;
        m_Size.height = height;
    }

    void Finalize(gfx::Device* device) override {}
    TexSize GetSize() const override { return m_Size; }
    u32 GetFormat() const override { return 0; }
    bool IsValid() const override { return true; }
    const TextureView* GetTextureView() const override { return nullptr; }
    TextureView* GetTextureView() override { return nullptr; }

private:
    /* 0x10 */ TexSize m_Size;
};
static_assert(sizeof(PlacementTextureInfo) == 0x18);

/// A texture that is stored in a file.
class ResourceTextureInfo : public TextureInfo {
public:
    NN_RUNTIME_TYPEINFO(TextureInfo)

    ResourceTextureInfo() {}
    ~ResourceTextureInfo() override {}

    void Finalize(gfx::Device* device) override {
        if (!m_pResTexture)
            return;

        auto& data = m_pResTexture->ToData();
        auto* texture = static_cast<TextureImpl*>(data.pTexture.Get());
        if (!texture || texture->ToData()->state == 0)
            return;

        texture->Finalize(device);
        static_cast<TextureViewImpl*>(data.pTextureView.Get())->Finalize(device);
        m_pResTexture = nullptr;
    }

    TexSize GetSize() const override {
        const auto& info = m_pResTexture->ToData().textureInfoData;
        return TexSize(info.width, info.height);
    }

    u32 GetFormat() const override { return m_pResTexture->ToData().textureInfoData.imageFormat; }

    bool IsValid() const override {
        const TexSize size = GetSize();
        return size.width != 0 && size.height != 0;
    }

    const TextureView* GetTextureView() const override {
        return static_cast<const TextureView*>(m_pResTexture->ToData().pTextureView.Get());
    }
    TextureView* GetTextureView() override {
        return static_cast<TextureView*>(m_pResTexture->ToData().pTextureView.Get());
    }

private:
    // TODO: TTexture and TTextureView should call these.
    using TextureImpl = gfx::detail::TextureImpl<gfx::DefaultApi>;
    using TextureViewImpl = gfx::detail::TextureViewImpl<gfx::DefaultApi>;

    /* 0x10 */ gfx::ResTexture* m_pResTexture;
};
static_assert(sizeof(ResourceTextureInfo) == 0x18);

/// @param resource  A nn::gfx::ResTexture.
bool LoadTexture(ResourceTextureInfo* info, gfx::Device* device, const void* resource);

}  // namespace nn::ui2d
