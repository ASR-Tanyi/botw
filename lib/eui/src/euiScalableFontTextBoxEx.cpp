#include "eui/euiScalableFontTextBoxEx.h"
#include <nn/font/font_ScalableFont.h>
#include <nn/ui2d/ui2d_DynamicCast.h>
#include "eui/euiFontMgr.h"
#include "eui/euiScalableFontMgr.h"
#include "eui/euiTagProcessor.h"
#include "eui/euiTextSearcher.h"

namespace eui {

ScalableFontTextBoxEx::ScalableFontTextBoxEx(const nn::ui2d::ResTextBox* block,
                                             const nn::ui2d::ResTextBox* override_block,
                                             const nn::ui2d::BuildArgSet& arg,
                                             InitializeStringParam* param)
    : TextBoxEx(block, override_block, arg, param) {
    mFontMgr = static_cast<TextSearcher*>(arg.pTextSearcher)->getTagProcessor()->getFontMgr();
}

ScalableFontTextBoxEx::ScalableFontTextBoxEx(const ScalableFontTextBoxEx& other, LayoutEx* layout)
    : TextBoxEx(other, layout), mFontMgr(other.mFontMgr) {}

void ScalableFontTextBoxEx::Calculate(nn::ui2d::DrawInfo& draw_info, CalculateContext& context,
                                      bool force_dirty) {
    auto* font_mgr = mFontMgr->getScalableFontMgr();
    if (mState == State_Invalid) {
        if (!font_mgr->isUpdating())
            reserveRegisterGlyphs_(font_mgr);
    } else if (mState == State_Registering) {
        if (mUpdateCount < font_mgr->getUpdateCount()) {
            if (mUpdateCount + 1 < font_mgr->getUpdateCount()) {
                if (!font_mgr->isUpdating())
                    reserveRegisterGlyphs_(font_mgr);
            } else {
                mState = State_Registered;
                mUpdateCount = font_mgr->getUpdateCount();
                m_Bits.isDirty = true;
            }
        }
    } else if (mUpdateCount < font_mgr->getUpdateCount()) {
        // The glyphs may have been removed from the texture.
        if (!font_mgr->isUpdating())
            reserveRegisterGlyphs_(font_mgr);
    }

    if (mState != State_Registered)
        context._28 = true;
    TextBoxEx::Calculate(draw_info, context, force_dirty);
}

void ScalableFontTextBoxEx::reserveRegisterGlyphs_(ScalableFontMgr* font_mgr) {
    const auto* font = nn::ui2d::DynamicCast<const nn::font::ScalableFont*>(GetFont());
    if (!font)
        return;

    if (font_mgr->registerGlyphs(reinterpret_cast<const char16*>(GetString()), GetStringLength(),
                                 font, mFontMgr)) {
        mState = State_Registered;
        m_Bits.isDirty = true;
    } else {
        mState = State_Registering;
    }
    mUpdateCount = font_mgr->getUpdateCount();
}

u16 ScalableFontTextBoxEx::setStringNoPreproces(const char16* string, u16 length) {
    const u16 new_length = TextBoxEx::setStringNoPreproces(string, length);
    mState = State_Invalid;
    return new_length;
}

void ScalableFontTextBoxEx::DrawSelf(nn::ui2d::DrawInfo& draw_info,
                                     nn::gfx::CommandBuffer& command_buffer) {
    if (mState == State_Registered)
        TextBoxEx::DrawSelf(draw_info, command_buffer);
}

s32 ScalableFontTextBoxEx::doPreprocess_(sead::BufferedSafeStringBase<char16>* out, u32* out_length,
                                         u32* out_char_num, const char16* string, u32 length,
                                         s32 page, bool a7, void* user_data) {
    const s32 result = TextBoxEx::doPreprocess_(out, out_length, out_char_num, string, length, page,
                                                a7, user_data);
    mState = State_Invalid;
    return result;
}

}  // namespace eui
