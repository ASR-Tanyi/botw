/**
 * @file font_ResFont.h
 * @brief Font whose glyphs are stored in a file (bffnt).
 */

#pragma once

#include <nn/font/font_Font.h>
#include <nn/gfx/gfx_DescriptorSlot.h>
#include <nn/gfx/gfx_Texture.h>

namespace nn::font {

using RegisterTextureViewSlot = bool (*)(gfx::DescriptorSlot* slot,
                                         const gfx::TTextureView<gfx::DefaultApi>& view,
                                         void* user_data);

class ResFontBase : public Font {
public:
    NN_RUNTIME_TYPEINFO(Font)

    ResFontBase();
    ~ResFontBase() override;

    void RegisterTextureViewToDescriptorPool(RegisterTextureViewSlot callback, void* user_data);

    s32 GetWidth() const override;
    s32 GetHeight() const override;
    s32 GetAscent() const override;
    s32 GetDescent() const override;
    s32 GetMaxCharWidth() const override;
    Type GetType() const override;
    u32 GetTextureFormat() const override;
    s32 GetLineFeed() const override;
    CharWidths GetDefaultCharWidths() const override;
    void SetLineFeed(s32 line_feed) override;
    void SetDefaultCharWidths(const CharWidths& widths) override;
    bool SetAlternateChar(u32 c) override;
    s32 GetCharWidth(u32 c) const override;
    CharWidths GetCharWidths(u32 c) const override;
    void GetGlyph(Glyph* glyph, u32 c) const override;
    bool HasGlyph(u32 c) const override;
    s32 GetKerning(u32 c0, u32 c1) const override;
    CharacterCode GetCharacterCode() const override;
    s32 GetBaselinePos() const override;
    s32 GetCellHeight() const override;
    s32 GetCellWidth() const override;
    void SetLinearFilterEnabled(bool at_small, bool at_large) override;
    bool IsLinearFilterEnabledAtSmall() const override;
    bool IsLinearFilterEnabledAtLarge() const override;
    u32 GetTextureWrapFilterValue() const override;
    bool IsColorBlackWhiteInterpolationEnabled() const override;
    void SetColorBlackWhiteInterpolationEnabled(bool enabled) override;
    bool IsBorderEffectEnabled() const override;
    virtual s32 GetActiveSheetCount() const;

private:
    u8 _10[0xa0 - 0x10];
};

class ResFont : public ResFontBase {
public:
    NN_RUNTIME_TYPEINFO(ResFontBase)

    ResFont();
    ~ResFont() override;
    void Finalize(gfx::Device* device) override;

    bool SetResource(gfx::Device* device, void* data, gfx::TMemoryPool<gfx::DefaultApi>* pool,
                     ptrdiff_t pool_offset, size_t pool_size);
    bool SetResource(gfx::Device* device, void* data) {
        return SetResource(device, data, nullptr, 0, 0);
    }
    static void Unrelocate(void* data);

private:
    void* _a0;
};
static_assert(sizeof(ResFont) == 0xa8);

}  // namespace nn::font
