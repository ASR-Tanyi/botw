/**
 * @file font_ScalableFont.h
 * @brief Font that is rasterized at runtime.
 */

#pragma once

#include <nn/font/font_Font.h>

namespace nn::font {

class TextureCache;

class ScalableFont : public Font {
public:
    struct InitializeArg {
        void SetDefault();

        TextureCache* pTextureCache;
        u32 fontSize;
        u16 fontFace;
        bool isAlternateCharSpaceWithOriginalWidth;
        bool isIgnorePalt;
        s32 lockGroupIndex;
    };

    NN_RUNTIME_TYPEINFO(Font)

    ScalableFont();
    ~ScalableFont() override;

    void Initialize(const InitializeArg& arg);
    void RegisterAlternateCharGlyph() const;

    u16 GetFontFace() const { return m_FontFace; }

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

private:
    /* 0x10 */ TextureCache* m_pTextureCache;
    /* 0x18 */ u32 m_FontSize;
    /* 0x1c */ s32 m_Descent;
    /* 0x20 */ s32 m_Ascent;
    /* 0x24 */ s32 _24;
    /* 0x28 */ s32 _28;
    /* 0x2c */ CharWidths m_DefaultCharWidths;
    /* 0x30 */ u16 m_FontFace;
    /* 0x34 */ s32 _34;
};
static_assert(sizeof(ScalableFont) == 0x38);

}  // namespace nn::font
