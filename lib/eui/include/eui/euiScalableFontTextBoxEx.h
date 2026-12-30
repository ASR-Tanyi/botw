#pragma once

#include "eui/euiTextBoxEx.h"

namespace eui {

class FontMgr;
class ScalableFontMgr;

/// A text box whose font is rasterized on demand.
class ScalableFontTextBoxEx : public TextBoxEx {
public:
    NN_RUNTIME_TYPEINFO(TextBoxEx)

    ScalableFontTextBoxEx(const nn::ui2d::ResTextBox* block,
                          const nn::ui2d::ResTextBox* override_block,
                          const nn::ui2d::BuildArgSet& arg, InitializeStringParam* param);
    ScalableFontTextBoxEx(const ScalableFontTextBoxEx& other, LayoutEx* layout);
    ~ScalableFontTextBoxEx() override = default;

    void Calculate(nn::ui2d::DrawInfo& draw_info, CalculateContext& context,
                   bool force_dirty) override;
    void DrawSelf(nn::ui2d::DrawInfo& draw_info, nn::gfx::CommandBuffer& command_buffer) override;
    u16 setStringNoPreproces(const char16* string, u16 length) override;

private:
    enum State : u32 {
        State_Invalid = 0,
        /// The glyphs have been requested.
        State_Registering = 1,
        /// The glyphs can be displayed.
        State_Registered = 2,
    };

    void reserveRegisterGlyphs_(ScalableFontMgr* font_mgr);
    s32 doPreprocess_(sead::BufferedSafeStringBase<char16>* out, u32* out_length, u32* out_line_num,
                      const char16* string, u32 length, s32 page, bool a7,
                      void* user_data) override;

    /* 0x160 */ FontMgr* mFontMgr;
    /* 0x168 */ u32 mState = State_Invalid;
    /* 0x16c */ u32 mUpdateCount = 0;
};
static_assert(sizeof(ScalableFontTextBoxEx) == 0x170);

}  // namespace eui
