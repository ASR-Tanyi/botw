/**
 * @file font_Font.h
 * @brief Base class of all fonts.
 */

#pragma once

#include <basis/seadTypes.h>
#include <nn/font/font_Util.h>
#include <nn/gfx/gfx_Device.h>

namespace nn::font {

struct Rectangle {
    Rectangle() : left(0.0f), top(0.0f), right(0.0f), bottom(0.0f) {}
    ~Rectangle() {}

    f32 GetWidth() const { return right - left; }
    f32 GetHeight() const { return bottom - top; }

    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
};

struct CharWidths {
    s8 left;
    u8 glyphWidth;
    s8 charWidth;
    u8 rawWidth;
};

struct Glyph;

class Font {
public:
    enum Type { Type_Null, Type_Resource, Type_Pair, Type_Scalable };
    enum CharacterCode { CharacterCode_Unicode = 1, CharacterCode_Sjis, CharacterCode_Cp1252 };

    NN_RUNTIME_TYPEINFO_BASE()

    Font();
    virtual ~Font();
    virtual void Finalize(gfx::Device* device);

    virtual s32 GetWidth() const = 0;
    virtual s32 GetHeight() const = 0;
    virtual s32 GetAscent() const = 0;
    virtual s32 GetDescent() const = 0;
    virtual s32 GetMaxCharWidth() const = 0;
    virtual Type GetType() const = 0;
    virtual u32 GetTextureFormat() const = 0;
    virtual s32 GetLineFeed() const = 0;
    virtual CharWidths GetDefaultCharWidths() const = 0;
    virtual void SetLineFeed(s32 line_feed) = 0;
    virtual void SetDefaultCharWidths(const CharWidths& widths) = 0;
    virtual bool SetAlternateChar(u32 c) = 0;
    virtual s32 GetCharWidth(u32 c) const = 0;
    virtual CharWidths GetCharWidths(u32 c) const = 0;
    virtual void GetGlyph(Glyph* glyph, u32 c) const = 0;
    virtual bool HasGlyph(u32 c) const = 0;
    virtual s32 GetKerning(u32 c0, u32 c1) const = 0;
    virtual CharacterCode GetCharacterCode() const = 0;
    virtual s32 GetBaselinePos() const = 0;
    virtual s32 GetCellHeight() const = 0;
    virtual s32 GetCellWidth() const = 0;
    virtual void SetLinearFilterEnabled(bool at_small, bool at_large) = 0;
    virtual bool IsLinearFilterEnabledAtSmall() const = 0;
    virtual bool IsLinearFilterEnabledAtLarge() const = 0;
    virtual u32 GetTextureWrapFilterValue() const = 0;
    virtual bool IsColorBlackWhiteInterpolationEnabled() const = 0;
    virtual void SetColorBlackWhiteInterpolationEnabled(bool enabled) = 0;
    virtual bool IsBorderEffectEnabled() const = 0;

private:
    void* m_pTextureObject;
};

}  // namespace nn::font
