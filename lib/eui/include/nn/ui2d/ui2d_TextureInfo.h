/**
 * @file ui2d_TextureInfo.h
 * @brief Texture that can be used by a material.
 */

#pragma once

#include <basis/seadTypes.h>
#include <nn/font/font_Util.h>
#include <nn/gfx/gfx_DescriptorSlot.h>
#include <nn/gfx/gfx_Device.h>
#include <nn/gfx/gfx_Texture.h>

namespace nn::ui2d {

using TextureView = gfx::TTextureView<gfx::DefaultApi>;

struct TexSize {
    u16 width;
    u16 height;
};

namespace detail {

class TextureDescriptorSlot {
public:
    TextureDescriptorSlot() { ResetTextureDescriptorSlot(); }

    gfx::DescriptorSlotData& GetTextureDescriptorSlot() { return m_Slot; }
    const gfx::DescriptorSlotData& GetTextureDescriptorSlot() const { return m_Slot; }
    void ResetTextureDescriptorSlot() { m_Slot.value = InvalidSlotValue; }

private:
    static constexpr u64 InvalidSlotValue = 0xffffffffffffffff;

    gfx::DescriptorSlotData m_Slot;
};

}  // namespace detail

class TextureInfo : public detail::TextureDescriptorSlot {
public:
    NN_RUNTIME_TYPEINFO_BASE()

    TextureInfo() {
        m_Size.width = 0;
        m_Size.height = 0;
    }
    virtual ~TextureInfo() {}

    virtual void Finalize(gfx::Device* device) {}
    virtual TexSize GetSize() const { return m_Size; }
    virtual u32 GetFormat() const { return 0; }
    virtual bool IsValid() const { return true; }
    virtual const TextureView* GetTextureView() const { return nullptr; }
    virtual TextureView* GetTextureView() { return nullptr; }

protected:
    /* 0x10 */ TexSize m_Size;
};
static_assert(sizeof(TextureInfo) == 0x18);

}  // namespace nn::ui2d
