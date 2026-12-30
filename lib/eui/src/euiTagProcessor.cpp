#include "eui/euiTagProcessor.h"
#include <cstring>
#include <math/seadMathCalcCommon.h>
#include <nn/font/font_TextWriterBase.h>
#include "eui/euiFontMgr.h"
#include "eui/euiMessageMgr.h"
#include "eui/euiMessageTag.h"

namespace eui {

static const MessageMgr::GradationColor cDefaultColor = {{0, 0, 0, 0xff}, {0, 0, 0, 0xff}};

TagProcessor::TagProcessor(MessageMgr* message_mgr, FontMgr* font_mgr)
    : mDefaultColor(cDefaultColor), mMessageMgr(message_mgr), mFontMgr(font_mgr) {}

TagProcessor::Operation TagProcessor::Process(u32 code, Context* context) {
    return process_(code, context, nullptr);
}

TagProcessor::Operation TagProcessor::CalculateRect(nn::font::Rectangle* rect, Context* context,
                                                    u32 code) {
    return process_(code, context, rect);
}

static void SetColor(sead::Color4u8* color, u8 r, u8 g, u8 b, u8 a) {
    color->r = r;
    color->g = g;
    color->b = b;
    color->a = a;
}

void TagProcessor::BeginPrint(Context* context) {
    // XXX: the alpha of the colors is set to the value of the blue component.
    const auto& top = context->writer->GetGradationStartColor();
    SetColor(&mDefaultColor.top, top.v[0], top.v[1], top.v[2], top.v[2]);
    const auto& bottom = context->writer->GetGradationEndColor();
    SetColor(&mDefaultColor.bottom, bottom.v[0], bottom.v[1], bottom.v[2], bottom.v[2]);
    mDefaultFont = mCurrentFont = context->writer->GetFont();
    mAlpha = 0xff;
    mTopAlpha = mDefaultColor.top.a;
    mBottomAlpha = mDefaultColor.bottom.a;
    if (mPrintDepth == 0) {
        mScaleX = context->hScale;
        mScaleY = context->vScale;
    }
    ++mPrintDepth;
}

void TagProcessor::EndPrint(Context* context) {
    --mPrintDepth;
}

void TagProcessor::BeginCalculateRect(Context* context) {
    mDefaultFont = mCurrentFont = context->writer->GetFont();
    if (mPrintDepth == 0) {
        mScaleX = context->hScale;
        mScaleY = context->vScale;
    }
    ++mPrintDepth;
}

void TagProcessor::EndCalculateRect(Context* context) {
    --mPrintDepth;
}

// NON_MATCHING: regalloc, block layout
s32 TagProcessor::preProcess(char16* out, u32* out_length, u32* out_char_num, u32 out_size,
                             const char16* str, u32 length, s32 page, u32 max_line_num,
                             bool ignore_line_feed, void* user_data) {
    u32 cur_length = 0;
    u32 cur_char_num = 0;
    *out_length = 0;
    *out_char_num = 0;
    out[0] = 0;

    const char16* end = str + length;
    // Find the beginning of the page. The last tags before the page still have an effect.
    const char16* font_tag = nullptr;
    u32 font_tag_length = 0;
    const char16* size_tag = nullptr;
    u32 size_tag_length = 0;
    const char16* color_tag = nullptr;
    u32 color_tag_length = 0;
    u32 line = 0;
    s32 cur_page = 0;
    while (cur_page < page) {
        if (str >= end)
            return PreProcessResult_PageNotFound;

        const char16 c = *str;
        if (IsMessageTag(c)) {
            const char16* next;
            const auto* tag = GetMessageTag(&next, str);
            if (!tag || next > end) {
                mMessageMgr->dumpLastGotMessageSetInfo();
                return PreProcessResult_InvalidTag;
            }

            if (tag->group == MessageTagGroup_System) {
                switch (tag->type) {
                case SystemTag_Font:
                    font_tag = str;
                    font_tag_length = CalcTextLength(str, next);
                    break;
                case SystemTag_Size:
                    size_tag = str;
                    size_tag_length = CalcTextLength(str, next);
                    break;
                case SystemTag_Color:
                    color_tag = str;
                    color_tag_length = CalcTextLength(str, next);
                    break;
                case SystemTag_PageBreak:
                    line = 0;
                    ++cur_page;
                    break;
                }
            }
            str = next;
        } else {
            if (c == '\n') {
                ++line;
                if (line >= max_line_num) {
                    line = 0;
                    ++cur_page;
                }
            }
            ++str;
        }
    }

    if (font_tag) {
        preProcessSystemTag_(reinterpret_cast<const TagInfo*>(font_tag), out, &cur_length,
                             &cur_char_num, out_size, font_tag, font_tag_length, user_data);
    }
    if (size_tag) {
        preProcessSystemTag_(reinterpret_cast<const TagInfo*>(size_tag), out, &cur_length,
                             &cur_char_num, out_size, size_tag, size_tag_length, user_data);
    }
    if (color_tag) {
        preProcessSystemTag_(reinterpret_cast<const TagInfo*>(color_tag), out, &cur_length,
                             &cur_char_num, out_size, color_tag, color_tag_length, user_data);
    }

    s32 result = PreProcessResult_Success;
    line = 0;
    u32 num_trailing_line_feeds = 0;
    while (str < end) {
        if (cur_length + 1 >= out_size) {
            mMessageMgr->dumpLastGotMessageSetInfo();
            result = PreProcessResult_BufferOverflow;
            break;
        }

        const char16 c = *str;
        if (IsMessageTag(c)) {
            const char16* next;
            const auto* tag = GetMessageTag(&next, str);
            if (!tag || next > end) {
                mMessageMgr->dumpLastGotMessageSetInfo();
                result = PreProcessResult_InvalidTag;
                break;
            }

            const u32 tag_length = next - str;
            if (tag->group == MessageTagGroup_System && tag->type == SystemTag_PageBreak) {
                result = page == -1 ? PreProcessResult_TooManyLines : PreProcessResult_NextPage;
                break;
            }

            switch (tag->group) {
            case MessageTagGroup_System:
                preProcessSystemTag_(tag, out, &cur_length, &cur_char_num, out_size, str,
                                     tag_length, user_data);
                break;
            case MessageTagGroup_Eui:
                preProcessEuiTag_(tag, out, &cur_length, &cur_char_num, out_size, str, tag_length,
                                  user_data);
                break;
            case MessageTagGroup_Grammar:
                preProcessGrammarTag_(tag, out, &cur_length, &cur_char_num, out_size, str,
                                      tag_length, user_data);
                break;
            default:
                preProcessAppTag_(tag, out, &cur_length, &cur_char_num, out_size, str, tag_length,
                                  user_data);
                break;
            }
            num_trailing_line_feeds = 0;
            str = next;
        } else {
            if (c >= ' ') {
                ++cur_char_num;
                num_trailing_line_feeds = 0;
            } else if (c == '\n') {
                ++line;
                if (page != -1 && line >= max_line_num) {
                    ++str;
                    result = str < end ? PreProcessResult_NextPage : PreProcessResult_Success;
                    break;
                }
                ++num_trailing_line_feeds;
            }
            out[cur_length++] = c;
            ++str;
        }
    }

    if (page == -1 && line >= max_line_num && result == PreProcessResult_Success)
        result = PreProcessResult_TooManyLines;

    if (num_trailing_line_feeds != 0 && ignore_line_feed) {
        if (cur_length < num_trailing_line_feeds)
            cur_length = 0;
        else
            cur_length -= num_trailing_line_feeds;
    }

    *out_length = cur_length;
    *out_char_num = cur_char_num;
    out[cur_length] = 0;
    return result;
}

/// @return the parameters of the tag.
static u8* WriteSystemTagHeader(char16* out, SystemTag type, u16 param_size) {
    auto* tag = reinterpret_cast<MessageTagInfo*>(out);
    tag->code = cMessageTagBegin;
    tag->group = MessageTagGroup_System;
    tag->type = type;
    tag->param_size = param_size;
    return reinterpret_cast<u8*>(tag + 1);
}

char16* TagProcessor::setAlphaTag(char16* out, bool reset, u8 alpha) {
    u8* params = WriteSystemTagHeader(out, SystemTag_Alpha, 2);
    params[0] = !reset;
    params[1] = alpha;
    return reinterpret_cast<char16*>(params + 2);
}

char16* TagProcessor::setSkipTag(char16* out, u16 length) {
    u8* params = WriteSystemTagHeader(out, SystemTag_Skip, 2);
    *reinterpret_cast<u16*>(params) = length;
    return reinterpret_cast<char16*>(params + 2);
}

char16* TagProcessor::setFitWidthTag(char16* out, u16 length, f32 width) {
    u8* params = WriteSystemTagHeader(out, SystemTag_FitWidth, 4);
    reinterpret_cast<u16*>(params)[0] = length;
    // The width is a fixed point number.
    reinterpret_cast<u16*>(params)[1] = sead::Mathf::round(width * 256.0f);
    return reinterpret_cast<char16*>(params + 4);
}

char16* TagProcessor::setSizeTag(char16* out, u16 size) {
    u8* params = WriteSystemTagHeader(out, SystemTag_Size, 2);
    *reinterpret_cast<u16*>(params) = size;
    return reinterpret_cast<char16*>(params + 2);
}

static char16* SetPictFontTag(char16* out, u16 font) {
    u8* params = WriteSystemTagHeader(out, SystemTag_PictFont, 2);
    *reinterpret_cast<u16*>(params) = font;
    return reinterpret_cast<char16*>(params + 2);
}

/// The parameters of ruby tags. They are followed by the ruby.
struct RubyTagParams {
    /// The size in bytes of the text that has the ruby.
    u16 base_size;
    /// The size of the ruby in bytes.
    u16 ruby_size;
};

void TagProcessor::preProcessSystemTag_(const TagInfo* tag, char16* out, u32* out_length,
                                        u32* out_char_num, u32 out_size, const char16* str,
                                        u32 length, void* user_data) {
    if (tag->type == SystemTag_Ruby && (!mMessageMgr->isRubyEnabled() || !mIsRubyEnabled))
        return;

    if (*out_length + length >= out_size)
        return;

    std::memcpy(out + *out_length, str, u32(length * sizeof(char16)));
    *out_length += length;
    if (tag->type == SystemTag_Ruby) {
        const auto* params = static_cast<const RubyTagParams*>(tag->getParams());
        *out_char_num += params->ruby_size / sizeof(char16);
    }
}

void TagProcessor::preProcessEuiTag_(const TagInfo* tag, char16* out, u32* out_length,
                                     u32* out_char_num, u32 out_size, const char16* str, u32 length,
                                     void* user_data) {
    if (tag->type == EuiTag_PictFont) {
        preProcessEuiPictFontTag_(tag, out, out_length, out_char_num, out_size, str, length,
                                  user_data);
        return;
    }

    if (*out_length + length >= out_size)
        return;

    std::memcpy(out + *out_length, str, u32(length * sizeof(char16)));
    *out_length += length;
}

void TagProcessor::preProcessGrammarTag_(const TagInfo* tag, char16* out, u32* out_length,
                                         u32* out_char_num, u32 out_size, const char16* str,
                                         u32 length, void* user_data) {}

void TagProcessor::preProcessEuiPictFontTag_(const TagInfo* tag, char16* out, u32* out_length,
                                             u32* out_char_num, u32 out_size, const char16* str,
                                             u32 length, void* user_data) {
    // A tag that changes the font, the character and a tag that restores the font.
    constexpr u32 cLength = 5 + 1 + 5;
    if (*out_length + cLength >= out_size)
        return;

    char16 code = 0;
    u16 font = 0;
    getPictFontCodeAndFont_(&code, &font, *static_cast<const u8*>(tag->getParams()));
    if (code == 0)
        return;

    char16* ptr = SetPictFontTag(out + *out_length, font);
    *ptr++ = code;
    SetPictFontTag(ptr, 0xffff);
    *out_length += cLength;
    *out_char_num += 1;
}

void TagProcessor::preProcessAppTag_(const TagInfo* tag, char16* out, u32* out_length,
                                     u32* out_char_num, u32 out_size, const char16* str, u32 length,
                                     void* user_data) {
    if (*out_length + length >= out_size)
        return;

    std::memcpy(out + *out_length, str, u32(length * sizeof(char16)));
    *out_length += length;
}

// NON_MATCHING: the end of the tag is calculated with a different base address
TagProcessor::Operation TagProcessor::process_(u16 code, Context* context,
                                               nn::font::Rectangle* rect) {
    if (!IsMessageTag(code)) {
        if (rect)
            return TagProcessorBase::CalculateRect(rect, context, code);
        return TagProcessorBase::Process(code, context);
    }

    // The context points to the character after the code.
    const char16* next;
    const auto* tag = GetMessageTag(&next, reinterpret_cast<const char16*>(context->str) - 1);
    if (!tag) {
        mMessageMgr->dumpLastGotMessageSetInfo();
        return Operation_EndDraw;
    }
    if (next > reinterpret_cast<const char16*>(context->strEnd)) {
        mMessageMgr->dumpLastGotMessageSetInfo();
        return Operation_EndDraw;
    }

    if (tag->group == MessageTagGroup_System) {
        switch (tag->type) {
        case SystemTag_Ruby:
            return processRubyTag_(tag, context, rect, next);
        case SystemTag_Font:
            return processFontTag_(tag, context, rect, next);
        case SystemTag_Size:
            return processSizeTag_(tag, context, rect, next);
        case SystemTag_Color:
            return processColorTag_(tag, context, rect, next);
        case SystemTag_PageBreak:
            return processPageBreakTag_(tag, context, rect, next);
        case SystemTag_Alpha:
            return processAlphaTag_(tag, context, rect, next);
        case SystemTag_PictFont:
            return processPictFontProcessTag_(tag, context, rect, next);
        case SystemTag_Skip:
            return processSkipTag_(tag, context, rect, next);
        case SystemTag_FitWidth:
            return processFitWidthTag_(tag, context, rect, next);
        default:
            return Operation_Default;
        }
    }

    if (tag->group == MessageTagGroup_Eui)
        return processEuiTag_(tag, context, rect, next);
    return processAppTag_(tag, context, rect, next);
}

TagProcessor::Operation TagProcessor::processEuiTag_(const TagInfo* tag, Context* context,
                                                     nn::font::Rectangle* rect,
                                                     const char16* next) {
    context->str = reinterpret_cast<const u16*>(next);
    return Operation_Default;
}

TagProcessor::Operation TagProcessor::processAppTag_(const TagInfo* tag, Context* context,
                                                     nn::font::Rectangle* rect,
                                                     const char16* next) {
    context->str = reinterpret_cast<const u16*>(next);
    return Operation_Default;
}

// NON_MATCHING: the tags of the base text are read in a different order
TagProcessor::Operation TagProcessor::processRubyTag_(const TagInfo* tag, Context* context,
                                                      nn::font::Rectangle* rect,
                                                      const char16* next) {
    context->str = reinterpret_cast<const u16*>(next);
    if (!mMessageMgr->isRubyEnabled() || rect || !mIsRubyEnabled)
        return Operation_Default;

    const auto* params = static_cast<const RubyTagParams*>(tag->getParams());
    const s32 base_char_num = params->base_size / sizeof(char16);
    const s32 ruby_length = params->ruby_size / sizeof(char16);
    const auto* ruby_text = reinterpret_cast<const char16*>(params + 1);

    // The text that has the ruby may contain tags that were added by preProcess.
    s32 base_length = 0;
    for (s32 num = 0; num < base_char_num;) {
        const char16* text = next + base_length;
        s32 length = 1;
        if (IsMessageTag(*text)) {
            const char16* tag_end;
            const auto* base_tag = GetMessageTag(&tag_end, text);
            length = CalcTextLength(text, tag_end);
            if (base_tag->group != MessageTagGroup_System || base_tag->type < SystemTag_Alpha)
                num += length;
        } else {
            ++num;
        }
        base_length += length;
    }

    constexpr s32 cBufferSize = 32;
    if (base_length <= 0 || base_length >= cBufferSize) {
        mMessageMgr->dumpLastGotMessageSetInfo();
        return Operation_Default;
    }
    if (ruby_length <= 0 || ruby_length >= cBufferSize) {
        mMessageMgr->dumpLastGotMessageSetInfo();
        return Operation_Default;
    }

    sead::WFixedSafeString<cBufferSize> ruby;
    ruby.copy(ruby_text, ruby_length);
    sead::WFixedSafeString<cBufferSize> base;
    base.copy(next, base_length);

    auto writer = *context->writer;
    if (const auto* font = mFontMgr->getRubyFont())
        writer.SetFont(*font);

    const f32 ruby_scale = getRubyScale_();
    const f32 ruby_scale_max = getRubyScaleMax_();
    const f32 base_line_offset = getRubyBaseLinkOffset_();
    const f32 char_space = getRubyCharSpace_();
    writer.SetDrawFlag(0x300);
    writer.SetLineSpace(0.0f);
    writer.SetCharSpace(char_space);
    const f32 scale = sead::Mathf::min(ruby_scale * context->writer->GetFontWidth() /
                                           writer.GetFont()->GetWidth(),
                                       ruby_scale_max);
    writer.SetItalicRatio(0.0f);
    writer.ResetTagProcessor();
    writer.SetScale(scale, scale);

    f32 base_width;
    {
        auto* tag_processor = context->writer->GetTagProcessor();
        TagProcessor base_tag_processor(mMessageMgr, mFontMgr);
        context->writer->SetTagProcessor(&base_tag_processor);
        base_width = context->writer->CalculateStringWidth(
            reinterpret_cast<const u16*>(base.cstr()), base_length);
        context->writer->SetTagProcessor(tag_processor);

        const f32 ruby_width =
            writer.CalculateStringWidth(reinterpret_cast<const u16*>(ruby.cstr()), ruby_length);
        // XXX: the number of characters is compared to a width.
        const f32 space = base_length - ruby_width;
        if (space > 0.0f) {
            const f32 extra_char_space = space / (ruby_length + 1);
            writer.MoveCursorX(extra_char_space);
            writer.SetCharSpace(char_space + extra_char_space);
        } else {
            writer.MoveCursorX((base_width - ruby_width) * 0.5f);
        }

        if (context->writer->GetItalicRatio() != 0.0f) {
            writer.MoveCursorX(context->writer->GetItalicRatio() * context->writer->GetScaleX() *
                               context->writer->GetFont()->GetWidth() * 0.5f);
        }
        writer.MoveCursorY(-context->writer->GetScaleY() *
                               context->writer->GetFont()->GetBaselinePos() -
                           base_line_offset);
        writer.Print(reinterpret_cast<const u16*>(ruby.cstr()), ruby_length);
    }
    return Operation_Default;
}

TagProcessor::Operation TagProcessor::processFontTag_(const TagInfo* tag, Context* context,
                                                      nn::font::Rectangle* rect,
                                                      const char16* next) {
    context->str = reinterpret_cast<const u16*>(next);
    const u16 font_idx = *static_cast<const u16*>(tag->getParams());
    auto* writer = context->writer;
    if (font_idx == 0xffff)
        writer->SetFont(*mDefaultFont);
    else
        writer->SetFont(*mFontMgr->getFontByMessageIndex(font_idx));
    mCurrentFont = context->writer->GetFont();
    return Operation_Default;
}

TagProcessor::Operation TagProcessor::processSizeTag_(const TagInfo* tag, Context* context,
                                                      nn::font::Rectangle* rect,
                                                      const char16* next) {
    context->str = reinterpret_cast<const u16*>(next);
    const f32 scale = *static_cast<const u16*>(tag->getParams()) / 100.0f;
    context->writer->SetScale(mScaleX * scale, mScaleY * scale);
    return Operation_Default;
}

static u8 MultiplyAlpha(u8 a, u8 b) {
    return a * b / 0xff;
}

// NON_MATCHING: the colors are loaded in a different order
TagProcessor::Operation TagProcessor::processColorTag_(const TagInfo* tag, Context* context,
                                                       nn::font::Rectangle* rect,
                                                       const char16* next) {
    context->str = reinterpret_cast<const u16*>(next);
    if (rect)
        return Operation_Default;

    const u16 color_idx = *static_cast<const u16*>(tag->getParams());
    const auto& color =
        color_idx == 0xffff ? mDefaultColor : mMessageMgr->getGradationColor(color_idx);
    mTopAlpha = color.top.a;
    mBottomAlpha = color.bottom.a;
    const nn::util::Unorm8x4 top_color = {
        {color.top.r, color.top.g, color.top.b, MultiplyAlpha(mAlpha, mTopAlpha)}};
    const nn::util::Unorm8x4 bottom_color = {
        {color.bottom.r, color.bottom.g, color.bottom.b, MultiplyAlpha(mAlpha, mBottomAlpha)}};
    context->writer->SetTextColor(top_color, bottom_color);
    return Operation_Default;
}

TagProcessor::Operation TagProcessor::processPageBreakTag_(const TagInfo* tag, Context* context,
                                                           nn::font::Rectangle* rect,
                                                           const char16* next) {
    context->str = reinterpret_cast<const u16*>(next);
    return Operation_NoCharSpace;
}

TagProcessor::Operation TagProcessor::processAlphaTag_(const TagInfo* tag, Context* context,
                                                       nn::font::Rectangle* rect,
                                                       const char16* next) {
    context->str = reinterpret_cast<const u16*>(next);
    if (rect)
        return Operation_Default;

    const auto* params = static_cast<const u8*>(tag->getParams());
    mAlpha = params[0] ? params[1] : 0xff;
    auto top = context->writer->GetGradationStartColor();
    auto bottom = context->writer->GetGradationEndColor();
    top.v[3] = MultiplyAlpha(mTopAlpha, mAlpha);
    bottom.v[3] = MultiplyAlpha(mBottomAlpha, mAlpha);
    context->writer->SetTextColor(top, bottom);
    context->writer->SetAlpha(mAlpha);
    return Operation_Default;
}

TagProcessor::Operation TagProcessor::processPictFontProcessTag_(const TagInfo* tag,
                                                                 Context* context,
                                                                 nn::font::Rectangle* rect,
                                                                 const char16* next) {
    context->str = reinterpret_cast<const u16*>(next);
    const u16* params = static_cast<const u16*>(tag->getParams());
    if (params[0] != 0xffff) {
        mPictFontScaleX = context->writer->GetScaleX();
        mPictFontScaleY = context->writer->GetScaleY();
        mItalicRatio = context->writer->GetItalicRatio();
        if (mItalicRatio > 0.0f) {
            const f32 offset = mItalicRatio * context->writer->GetFontWidth() * 0.5f;
            context->writer->MoveCursorX(offset);
        }

        const f32 height = context->writer->GetFontHeight();
        const auto* font = mFontMgr->getFontByMessageIndex(params[0]);
        const f32 font_height = font->GetHeight();
        const f32 font_scale = getPictFontScale_();
        const f32 scale = height / font_height * font_scale;
        context->writer->SetFont(*font);
        context->writer->SetItalicRatio(0.0f);
        context->writer->SetScale(scale, scale);
    } else {
        context->writer->SetFont(*mCurrentFont);
        context->writer->SetScale(mPictFontScaleX, mPictFontScaleY);
        context->writer->SetItalicRatio(mItalicRatio);
        if (mItalicRatio > 0.0f) {
            const f32 offset = mItalicRatio * context->writer->GetFontWidth() * -0.5f;
            context->writer->MoveCursorX(offset);
        }
    }
    return Operation_Default;
}

TagProcessor::Operation TagProcessor::processSkipTag_(const TagInfo* tag, Context* context,
                                                      nn::font::Rectangle* rect,
                                                      const char16* next) {
    const u16 length = *static_cast<const u16*>(tag->getParams());
    const auto* end = reinterpret_cast<const char16*>(context->strEnd);
    for (s32 i = 0; i < length && next < end;) {
        if (IsMessageTag(*next)) {
            GetMessageTag(&next, next);
        } else {
            ++next;
            ++i;
        }
    }
    context->str = reinterpret_cast<const u16*>(next);
    return Operation_Default;
}

TagProcessor::Operation TagProcessor::processFitWidthTag_(const TagInfo* tag, Context* context,
                                                          nn::font::Rectangle* rect,
                                                          const char16* next) {
    const auto* params = static_cast<const u16*>(tag->getParams());
    const u16 length = params[0];
    const u16 width_ratio = params[1];

    const char16* end = next;
    for (s32 i = 0; i < length;) {
        if (IsMessageTag(*end)) {
            GetMessageTag(&end, end);
        } else {
            ++end;
            ++i;
        }
    }

    const u16 text_length = CalcTextLength(next, end);
    nn::font::Rectangle text_rect;
    context->writer->CalculateStringRect(&text_rect, reinterpret_cast<const u16*>(next),
                                         text_length);
    const f32 text_width = text_rect.GetWidth();
    const f32 font_width = context->writer->GetFontWidth();
    const f32 width = width_ratio / 256.0f * font_width;
    if (width < text_width)
        context->writer->SetScaleX(width / text_width * context->writer->GetScaleX());
    context->str = reinterpret_cast<const u16*>(next);
    return Operation_Default;
}

f32 TagProcessor::getRubyScale_() const {
    return 0.4f;
}

f32 TagProcessor::getRubyScaleMax_() const {
    return 1.0f;
}

f32 TagProcessor::getRubyBaseLinkOffset_() const {
    return 0.0f;
}

f32 TagProcessor::getRubyCharSpace_() const {
    return 0.0f;
}

f32 TagProcessor::getPictFontScale_() const {
    return 1.0f;
}

void TagProcessor::getPictFontCodeAndFont_(char16* code, u16* font, u8 idx) const {
    *code = 0;
    *font = 0;
}

}  // namespace eui
