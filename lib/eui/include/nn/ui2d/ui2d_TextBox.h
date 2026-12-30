/**
 * @file ui2d_TextBox.h
 * @brief Pane that displays a text.
 */

#pragma once

#include <basis/seadTypes.h>
#include <nn/font/font_Font.h>
#include <nn/font/font_TagProcessorBase.h>
#include <nn/font/font_TextWriterBase.h>
#include <nn/ui2d/ui2d_Pane.h>
#include <nn/ui2d/ui2d_TextSearcher.h>
#include <nn/ui2d/ui2d_Types.h>

namespace nn::ui2d {

class BuildResultInformation;
struct ResTextBox;

class TextBox : public Pane {
public:
    NN_RUNTIME_TYPEINFO(Pane)

    struct InitializeStringParam {
        /* 0x00 */ const void* pTextBlock;
        /* 0x08 */ const void* pTextIdBlock;
        /* 0x10 */ size_t _10;
        /* 0x18 */ size_t allocStringLength;
        /* 0x20 */ void* _20;
    };

    TextBox(BuildResultInformation* info, gfx::Device* device, InitializeStringParam* param,
            const ResTextBox* block, const ResTextBox* override_block, const BuildArgSet& arg);
    TextBox(const TextBox& other, gfx::Device* device);
    ~TextBox() override;

    void Finalize(gfx::Device* device) override;
    util::Unorm8x4 GetVertexColor(s32 idx) const override;
    void SetVertexColor(s32 idx, const util::Unorm8x4& value) override;
    u8 GetVertexColorElement(s32 idx) const override;
    void SetVertexColorElement(s32 idx, u8 value) override;
    u8 GetMaterialCount() const override;
    Material* GetMaterial(s32 idx) const override;
    void Calculate(DrawInfo& draw_info, CalculateContext& context, bool force_dirty) override;
    void DrawSelf(DrawInfo& draw_info, gfx::CommandBuffer& command_buffer) override;

    virtual void InitializeString(BuildResultInformation* info, gfx::Device* device,
                                  const BuildArgSet& arg, const InitializeStringParam& param);
    virtual void AllocateStringBuffer(gfx::Device* device, u16 length);
    virtual void AllocateStringBuffer(gfx::Device* device, u16 length, u16 max_line_count);
    virtual void FreeStringBuffer(gfx::Device* device);
    /// @return the length of the text.
    virtual u16 SetString(const u16* string, u16 dst_idx);
    virtual u16 SetStringUtf8(const char* string, u16 dst_idx);
    virtual u16 SetString(const u16* string, u16 dst_idx, u16 length);
    virtual u16 SetStringUtf8(const char* string, u16 dst_idx, u16 length);

    u16 GetStringBufferLength() const;
    font::Rectangle GetTextDrawRect() const;
    const font::Font* GetFont() const;
    void SetFontSize(const Size& size);

    HorizontalPosition GetTextPositionX() const { return HorizontalPosition(m_TextPosition & 3); }
    const u16* GetString() const { return m_pString; }
    u16 GetStringLength() const { return m_StringLength; }
    const char* GetTextId() const { return m_pTextId; }
    const Size& GetFontSize() const { return m_FontSize; }
    f32 GetLineSpace() const { return m_LineSpace; }
    f32 GetCharSpace() const { return m_CharSpace; }
    font::TagProcessorBase<u16>* GetTagProcessor() const { return m_pTagProcessor; }
    void SetTagProcessor(font::TagProcessorBase<u16>* tag_processor) {
        const bool changed = m_pTagProcessor != tag_processor;
        UpdateDirty(changed);
        if (changed)
            m_pTagProcessor = tag_processor;
    }
    void SetUtf8(bool utf8) { m_Bits.isUtf8 = utf8; }

protected:
    void UpdateDirty(bool dirty) { m_Bits.isDirty |= dirty; }

    void LoadMtx(DrawInfo& draw_info) override;
    virtual void SetupTextWriter(font::TextWriterBase<u16>* writer);
    virtual void SetupTextWriterUtf8(font::TextWriterBase<char>* writer);
    /// @return whether a text was set.
    virtual bool InitializeStringWithTextSearcherInfo(gfx::Device* device, const BuildArgSet& arg,
                                                      const TextSearcher::TextInfo& info);
    virtual bool InitializeStringWithTextSearcherInfoUtf8(gfx::Device* device,
                                                          const BuildArgSet& arg,
                                                          const TextSearcher::TextInfoUtf8& info);

    struct Bits {
        u8 _0 : 2;
        /// The text must be laid out again.
        u8 isDirty : 1;
        u8 _3 : 3;
        u8 isUtf8 : 1;
        u8 _7 : 1;
    };

    /* 0x0e0 */ u16* m_pString;
    /* 0x0e8 */ const char* m_pTextId;
    /* 0x0f0 */ util::Unorm8x4 m_TextColors[2];
    /* 0x0f8 */ const font::Font* m_pFont;
    /* 0x100 */ Size m_FontSize;
    /* 0x108 */ f32 m_LineSpace;
    /* 0x10c */ f32 m_CharSpace;
    /* 0x110 */ font::TagProcessorBase<u16>* m_pTagProcessor;
    /* 0x118 */ u16 m_StringBufferLength;
    /* 0x11a */ u16 m_StringLength;
    /* 0x11c */ Bits m_Bits;
    /* 0x11d */ u8 m_TextAlignment;
    /* 0x11e */ u8 m_TextPosition;
    /* 0x120 */ void* m_pMaterial;
    /* 0x128 */ u8 _128[0x38];
};
static_assert(sizeof(TextBox) == 0x160);

}  // namespace nn::ui2d
