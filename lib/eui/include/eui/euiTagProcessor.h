#pragma once

#include <nn/font/font_TagProcessorBase.h>
#include "eui/euiMessageMgr.h"
#include "message/seadMessageSet.h"

namespace eui {

class FontMgr;

/// Handles the tags of messages.
class TagProcessor : public nn::font::TagProcessorBase<u16> {
public:
    NN_RUNTIME_TYPEINFO(nn::font::TagProcessorBase<u16>)

    using Context = nn::font::PrintContext<u16>;
    using TagInfo = sead::MessageSet<char16>::TagInfo;

    enum PreProcessResult {
        PreProcessResult_Success = 0,
        PreProcessResult_NextPage = 1,
        PreProcessResult_PageNotFound = 2,
        PreProcessResult_InvalidTag = 3,
        PreProcessResult_TooManyLines = 4,
        PreProcessResult_BufferOverflow = 5,
    };

    TagProcessor(MessageMgr* message_mgr, FontMgr* font_mgr);
    ~TagProcessor() override = default;

    Operation Process(u32 code, Context* context) override;
    Operation CalculateRect(nn::font::Rectangle* rect, Context* context, u32 code) override;
    void BeginPrint(Context* context) override;
    void EndPrint(Context* context) override;
    void BeginCalculateRect(Context* context) override;
    void EndCalculateRect(Context* context) override;

    /// Replaces the tags that cannot be processed when the message is printed.
    /// @param page  The page to get or -1 for all pages.
    virtual s32 preProcess(char16* out, u32* out_length, u32* out_char_num, u32 out_size,
                           const char16* str, u32 length, s32 page, u32 max_line_num,
                           bool ignore_line_feed, void* user_data);

    static char16* setAlphaTag(char16* out, bool reset, u8 alpha);
    static char16* setSkipTag(char16* out, u16 length);
    static char16* setFitWidthTag(char16* out, u16 length, f32 width);
    static char16* setSizeTag(char16* out, u16 size);

    FontMgr* getFontMgr() const { return mFontMgr; }

    void setRubyEnabled(bool enabled) { mIsRubyEnabled = enabled; }

protected:
    virtual void preProcessSystemTag_(const TagInfo* tag, char16* out, u32* out_length,
                                      u32* out_char_num, u32 out_size, const char16* str,
                                      u32 length, void* user_data);
    virtual void preProcessEuiTag_(const TagInfo* tag, char16* out, u32* out_length,
                                   u32* out_char_num, u32 out_size, const char16* str, u32 length,
                                   void* user_data);
    virtual void preProcessEuiPictFontTag_(const TagInfo* tag, char16* out, u32* out_length,
                                           u32* out_char_num, u32 out_size, const char16* str,
                                           u32 length, void* user_data);
    virtual void preProcessGrammarTag_(const TagInfo* tag, char16* out, u32* out_length,
                                       u32* out_char_num, u32 out_size, const char16* str,
                                       u32 length, void* user_data);
    virtual void preProcessAppTag_(const TagInfo* tag, char16* out, u32* out_length,
                                   u32* out_char_num, u32 out_size, const char16* str, u32 length,
                                   void* user_data);
    virtual Operation process_(u16 code, Context* context, nn::font::Rectangle* rect);
    virtual Operation processEuiTag_(const TagInfo* tag, Context* context,
                                     nn::font::Rectangle* rect, const char16* next);
    virtual Operation processAppTag_(const TagInfo* tag, Context* context,
                                     nn::font::Rectangle* rect, const char16* next);
    virtual Operation processRubyTag_(const TagInfo* tag, Context* context,
                                      nn::font::Rectangle* rect, const char16* next);
    virtual Operation processFontTag_(const TagInfo* tag, Context* context,
                                      nn::font::Rectangle* rect, const char16* next);
    virtual Operation processSizeTag_(const TagInfo* tag, Context* context,
                                      nn::font::Rectangle* rect, const char16* next);
    virtual Operation processColorTag_(const TagInfo* tag, Context* context,
                                       nn::font::Rectangle* rect, const char16* next);
    virtual Operation processPageBreakTag_(const TagInfo* tag, Context* context,
                                           nn::font::Rectangle* rect, const char16* next);
    virtual Operation processAlphaTag_(const TagInfo* tag, Context* context,
                                       nn::font::Rectangle* rect, const char16* next);
    virtual Operation processPictFontProcessTag_(const TagInfo* tag, Context* context,
                                                 nn::font::Rectangle* rect, const char16* next);
    virtual Operation processSkipTag_(const TagInfo* tag, Context* context,
                                      nn::font::Rectangle* rect, const char16* next);
    virtual Operation processFitWidthTag_(const TagInfo* tag, Context* context,
                                          nn::font::Rectangle* rect, const char16* next);
    virtual f32 getRubyScale_() const;
    virtual f32 getRubyScaleMax_() const;
    virtual f32 getRubyBaseLinkOffset_() const;
    virtual f32 getRubyCharSpace_() const;
    virtual f32 getPictFontScale_() const;
    virtual void getPictFontCodeAndFont_(char16* code, u16* font, u8 idx) const;

    /* 0x08 */ MessageMgr::GradationColor mDefaultColor;
    /* 0x10 */ const nn::font::Font* mDefaultFont = nullptr;
    /* 0x18 */ const nn::font::Font* mCurrentFont = nullptr;
    /* 0x20 */ f32 mItalicRatio = 0.0f;
    /* 0x24 */ f32 mPictFontScaleX = 0.0f;
    /* 0x28 */ f32 mPictFontScaleY = 0.0f;
    /* 0x2c */ f32 mScaleX = 1.0f;
    /* 0x30 */ f32 mScaleY = 1.0f;
    /* 0x34 */ s32 mPrintDepth = 0;
    /* 0x38 */ MessageMgr* mMessageMgr;
    /* 0x40 */ FontMgr* mFontMgr;
    /* 0x48 */ bool mIsRubyEnabled = true;
    /* 0x49 */ u8 mAlpha = 0xff;
    /* 0x4a */ u8 mTopAlpha = 0xff;
    /* 0x4b */ u8 mBottomAlpha = 0xff;
};
static_assert(sizeof(TagProcessor) == 0x50);

}  // namespace eui
