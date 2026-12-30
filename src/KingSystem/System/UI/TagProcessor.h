#pragma once

#include <eui/euiGrammar.h>
#include <eui/euiTagProcessor.h>
#include <math/seadMathCalcCommon.h>

namespace ksys::ui {

class TagProcessor : public eui::TagProcessor {
public:
    NN_RUNTIME_TYPEINFO(eui::TagProcessor)

    TagProcessor(eui::MessageMgr* message_mgr, eui::FontMgr* font_mgr);
    ~TagProcessor() override = default;

    bool isSmallText() const { return mIsSmallText; }
    bool hasColoredText() const { return mHasColoredText; }

    s32 preProcess(char16* out, u32* out_length, u32* out_char_num, u32 out_size, const char16* str,
                   u32 length, s32 page, u32 max_line_num, bool ignore_line_feed,
                   void* user_data) override;

protected:
    /// The state of preProcess.
    struct PreProcessContext {
        /// 1: the first letter of the next word is made uppercase. 2: lowercase.
        /* 0x00 */ s32 next_word_case = 0;
        /* 0x04 */ eui::Grammar::WordAttr word_attr{};
        /* 0x08 */ s32 count = sead::Mathi::maxNumber();
        /* 0x10 */ const char16* str;
        /* 0x18 */ u32 length;
        /// The tag before the last article.
        /* 0x20 */ char16* article_tag = nullptr;
        /* 0x28 */ u16 article_length = 0;
        /* 0x2a */ u16 article_type = 1;
        /// In percent.
        /* 0x2c */ u16 text_size = 100;
    };

    void preProcessSystemTag_(const TagInfo* tag, char16* out, u32* out_length, u32* out_char_num,
                              u32 out_size, const char16* str, u32 length,
                              void* user_data) override;
    void preProcessGrammarTag_(const TagInfo* tag, char16* out, u32* out_length, u32* out_char_num,
                               u32 out_size, const char16* str, u32 length,
                               void* user_data) override;
    void preProcessAppTag_(const TagInfo* tag, char16* out, u32* out_length, u32* out_char_num,
                           u32 out_size, const char16* str, u32 length, void* user_data) override;
    Operation processPictFontProcessTag_(const TagInfo* tag, Context* context,
                                         nn::font::Rectangle* rect, const char16* next) override;
    f32 getRubyScale_() const override;
    f32 getRubyScaleMax_() const override;
    f32 getRubyBaseLinkOffset_() const override;
    f32 getPictFontScale_() const override;
    void getPictFontCodeAndFont_(char16* code, u16* font, u8 idx) const override;

private:
    /* 0x50 */ void* _50 = nullptr;
    /* 0x58 */ f32 mPictFontScale = 1.4;
    /// Whether the message begins with small text.
    /* 0x5c */ bool mIsSmallText = false;
    /// Whether the color of some characters is different from the default color.
    /* 0x5d */ bool mHasColoredText = false;
};
static_assert(sizeof(TagProcessor) == 0x60);

}  // namespace ksys::ui
