/**
 * @file font_TextWriterBase.h
 * @brief Prints strings.
 */

#pragma once

#include <basis/seadTypes.h>
#include <nn/font/font_Font.h>
#include <nn/font/font_TagProcessorBase.h>
#include <nn/util/util_MathTypes.h>

namespace nn::font {

class DispStringBuffer;

class CharWriter {
public:
    CharWriter();
    ~CharWriter();

    void SetFontSize(f32 width, f32 height);
    f32 GetFontWidth() const;
    f32 GetFontHeight() const;
    f32 GetFontAscent() const;

    void SetFont(const Font& font) { m_pFont = &font; }
    const Font* GetFont() const { return m_pFont; }

    void SetTextColor(const util::Unorm8x4& top, const util::Unorm8x4& bottom) {
        m_TextColors[0] = top;
        m_TextColors[1] = bottom;
    }
    const util::Unorm8x4& GetGradationStartColor() const { return m_TextColors[0]; }
    const util::Unorm8x4& GetGradationEndColor() const { return m_TextColors[1]; }

    void SetScale(f32 h_scale, f32 v_scale) {
        m_HScale = h_scale;
        m_VScale = v_scale;
    }
    f32 GetScaleX() const { return m_HScale; }
    f32 GetScaleY() const { return m_VScale; }
    void SetScaleX(f32 scale) { m_HScale = scale; }

    f32 GetCursorX() const { return m_CursorX; }
    f32 GetCursorY() const { return m_CursorY; }
    void SetCursorX(f32 x) { m_CursorX = x; }
    void SetCursorY(f32 y) { m_CursorY = y; }
    void MoveCursorX(f32 dx) { m_CursorX += dx; }
    void MoveCursorY(f32 dy) { m_CursorY += dy; }

    f32 GetItalicRatio() const { return m_ItalicRatio; }
    void SetItalicRatio(f32 ratio) { m_ItalicRatio = ratio; }

    void SetAlpha(u8 alpha) { m_Alpha = alpha; }

protected:
    /* 0x00 */ util::Unorm8x4 m_TextColors[2];
    /* 0x08 */ u32 _8;
    /* 0x0c */ f32 m_HScale;
    /* 0x10 */ f32 m_VScale;
    /* 0x14 */ f32 m_CursorX;
    /* 0x18 */ f32 m_CursorY;
    /* 0x1c */ f32 m_CursorZ;
    /* 0x20 */ f32 m_FixedWidth;
    /* 0x24 */ f32 m_ItalicRatio;
    /* 0x28 */ const Font* m_pFont;
    /* 0x30 */ DispStringBuffer* m_pDispStringBuffer;
    /* 0x38 */ bool m_IsWidthFixed;
    /* 0x39 */ u8 m_Alpha;
};

template <typename CharType>
class TextWriterBase : public CharWriter {
public:
    TextWriterBase();
    ~TextWriterBase();

    f32 GetLineHeight() const;
    f32 CalculateStringWidth(const CharType* str, s32 length) const;
    void CalculateStringRect(Rectangle* rect, const CharType* str, s32 length) const;
    /// @return the position of the first character that exceeds the width limit.
    const CharType* FindPosOfWidthLimit(const CharType* str, s32 length) const;
    f32 Print(const CharType* str, s32 length);

    void SetWidthLimit(f32 limit) { m_WidthLimit = limit; }
    void ResetWidthLimit() { m_WidthLimit = 3.40282347e+38f; }
    void SetCharSpace(f32 space) { m_CharSpace = space; }
    f32 GetCharSpace() const { return m_CharSpace; }
    void SetLineSpace(f32 space) { m_LineSpace = space; }
    void SetDrawFlag(u32 flag) { m_DrawFlag = flag; }

    TagProcessorBase<CharType>* GetTagProcessor() const { return m_pTagProcessor; }
    void SetTagProcessor(TagProcessorBase<CharType>* tag_processor) {
        m_pTagProcessor = tag_processor;
    }
    void ResetTagProcessor() { m_pTagProcessor = &g_TagProcessor; }

private:
    static TagProcessorBase<CharType> g_TagProcessor;

    /* 0x3c */ f32 m_WidthLimit;
    /* 0x40 */ f32 m_CharSpace;
    /* 0x44 */ f32 m_LineSpace;
    /* 0x48 */ s32 _48;
    /* 0x4c */ s32 m_TabWidth;
    /* 0x50 */ u32 m_DrawFlag;
    /* 0x58 */ TagProcessorBase<CharType>* m_pTagProcessor;
    /* 0x60 */ u8 _60;
    /* 0x61 */ u8 _61;
};
static_assert(sizeof(TextWriterBase<u16>) == 0x68);

}  // namespace nn::font
