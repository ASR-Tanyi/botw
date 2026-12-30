#include "eui/euiTextBoxEx.h"
#include <math/seadMathCalcCommon.h>
#include <nn/ui2d/ui2d_ResExtUserData.h>
#include "eui/euiLayoutEx.h"
#include "eui/euiLetterAnimControl.h"
#include "eui/euiMessageString.h"
#include "eui/euiScreen.h"
#include "eui/euiTagProcessor.h"
#include "eui/euiTextSearcher.h"
#include "eui/euiUtil.h"

// TODO: move this to sead.
template <>
const sead::WSafeString sead::WSafeString::cEmptyString;

namespace eui {

namespace {

constexpr s32 cPreprocessBufferSize = 0x800;
/// The number of additional characters that are needed for the letter animation.
constexpr s32 cLetterAnimLength = 10;

/// @return the number of elements that fit into an area.
s32 CalcMaxNum(f32 area_size, f32 size, f32 space) {
    const f32 rest = area_size - size;
    if (rest < 0.0f)
        return 1;
    return sead::Mathf::floor(rest / (size + space)) + 1;
}

s32 CalcStringLength(const u16* string) {
    s32 length = 0;
    for (; *string != 0; ++string)
        ++length;
    return length;
}

const u16* ToU16(const char16* string) {
    return reinterpret_cast<const u16*>(string);
}

}  // namespace

TextBoxEx::TextBoxEx(const nn::ui2d::ResTextBox* block, const nn::ui2d::ResTextBox* override_block,
                     const nn::ui2d::BuildArgSet& arg, InitializeStringParam* param)
    : TextBox(nullptr, GetGfxDevice(), param, block, override_block, arg) {
    SetUtf8(false);
    SetTagProcessor(static_cast<TextSearcher*>(arg.pTextSearcher)->getTagProcessor());
    if (FindExtUserDataByName("LetterAnimOn"))
        param->allocStringLength += cLetterAnimLength;
}

TextBoxEx::TextBoxEx(const TextBoxEx& other, LayoutEx* layout) : TextBox(other, GetGfxDevice()) {
    if (auto* screen = layout->getScreen())
        createLetterAnimControl_(&screen->getControls(), layout);
}

void TextBoxEx::InitializeString(nn::ui2d::BuildResultInformation* info, nn::gfx::Device* device,
                                 const nn::ui2d::BuildArgSet& arg,
                                 const InitializeStringParam& param) {
    TextBox::InitializeString(info, device, arg, param);
    adjustText_(static_cast<LayoutEx*>(arg.pLayout));
}

u16 TextBoxEx::setMessageString(const MessageString& message, void* user_data) {
    return doSetString_(message.getText(), message.getLength(), nullptr, -1, false, user_data);
}

u16 TextBoxEx::setMessageStringWithPage(const MessageString& message, bool* has_page, u32 page,
                                        bool a4, void* user_data) {
    return doSetString_(message.getText(), message.getLength(), has_page, page, a4, user_data);
}

u16 TextBoxEx::SetString(const u16* string, u16 dst_idx) {
    return SetString(string, dst_idx, CalcStringLength(string));
}

u16 TextBoxEx::SetString(const u16* string, u16 dst_idx, u16 length) {
    return doSetString_(reinterpret_cast<const char16*>(string), length, nullptr, -1, false,
                        nullptr);
}

u16 TextBoxEx::setStringWithPage(const char16* string, u16 length, bool* has_page, u32 page,
                                 bool a5, void* user_data) {
    return doSetString_(string, length, has_page, page, a5, user_data);
}

u16 TextBoxEx::setStringNoPreproces(const char16* string, u16 length) {
    if (string)
        return TextBox::SetString(ToU16(string), 0, length);
    return TextBox::SetString(ToU16(sead::WSafeString::cEmptyString.cstr()), 0, 0);
}

void TextBoxEx::processAppTag(
    sead::IDelegate1<const sead::MessageSet<char16>::TagInfo*>* callback) {
    const MessageString message(GetStringLength(), reinterpret_cast<const char16*>(GetString()));
    ProcessMessageAppTag(message, callback);
}

inline u32 TextBoxEx::calcMaxLineNum_() const {
    return CalcMaxNum(GetSize().height, GetFontSize().height, GetLineSpace());
}

bool TextBoxEx::InitializeStringWithTextSearcherInfo(nn::gfx::Device* device,
                                                     const nn::ui2d::BuildArgSet& arg,
                                                     const nn::ui2d::TextSearcher::TextInfo& info) {
    const bool letter_anim = getLetterAnimSpeed_(nullptr);

    // If the text can be changed, there must be enough space for other texts.
    u32 min_length = 0;
    u32 min_char_num = 0;
    if (isTextChangeOn_()) {
        const u32 line_num = calcMaxLineNum_();
        const f32 pane_width = GetSize().width;
        f32 char_width = GetFontSize().width * 0.4f;
        f32 scale = 0.0f;
        if (getTextAdjustMinScale_(&scale))
            char_width *= scale;
        min_char_num = CalcMaxNum(pane_width, char_width, GetCharSpace()) * line_num;
        min_length = min_char_num * 2;
        if (letter_anim)
            min_length += cLetterAnimLength;
    }

    const char16* text = info.text;
    if (text) {
        sead::WFixedSafeString<cPreprocessBufferSize> string;
        u32 length = 0;
        u32 char_num = 0;
        doPreprocess_(&string, &length, &char_num, text, info.length, -1, false, nullptr);

        u32 buffer_length = length;
        if (length == 0 || char_num == 0) {
            char_num = 1;
            buffer_length = 1;
        }
        if (letter_anim)
            buffer_length += cLetterAnimLength;

        const u32 min_buffer_length = info.bufferLength;
        const s32 forced_length = info.forceAssignBufferLength;
        buffer_length = sead::Mathu::max(min_buffer_length, buffer_length);
        buffer_length = sead::Mathu::max(buffer_length, min_length);
        u32 max_char_num = sead::Mathu::max(min_buffer_length, char_num);
        max_char_num = sead::Mathu::max(max_char_num, min_char_num);
        if (forced_length > 0) {
            buffer_length = sead::Mathu::max(buffer_length, forced_length * 2);
            max_char_num = sead::Mathu::max(max_char_num, forced_length);
        }

        AllocateStringBuffer(device, buffer_length, max_char_num);
        TextBox::SetString(ToU16(string.cstr()), 0, length);
        return true;
    }

    if (min_length != 0) {
        if (info.forceAssignBufferLength > 0) {
            min_length = sead::Mathu::max(min_length, u32(info.forceAssignBufferLength) * 2 +
                                                          (letter_anim ? cLetterAnimLength : 0));
            min_char_num = sead::Mathu::max(min_char_num, info.forceAssignBufferLength);
        }
        AllocateStringBuffer(device, min_length, min_char_num);
    }
    return false;
}

void TextBoxEx::setTextOverWarningMargin(f32 margin) {}

u16 TextBoxEx::doSetString_(const char16* string, u16 length, bool* has_page, s32 page, bool a5,
                            void* user_data) {
    if (string) {
        sead::WFixedSafeString<cPreprocessBufferSize> out;
        u32 out_length = 0;
        u32 char_num = 0;
        const s32 result =
            doPreprocess_(&out, &out_length, &char_num, string, length, page, a5, user_data);
        if (has_page)
            *has_page = result == TagProcessor::PreProcessResult_NextPage;
        const u16 new_length = TextBox::SetString(ToU16(out.cstr()), 0, out_length);
        adjustText_(nullptr);
        return new_length;
    }

    if (has_page)
        *has_page = false;
    return TextBox::SetString(ToU16(sead::WSafeString::cEmptyString.cstr()), 0, 0);
}

s32 TextBoxEx::doPreprocess_(sead::BufferedSafeStringBase<char16>* out, u32* out_length,
                             u32* out_char_num, const char16* string, u32 length, s32 page, bool a7,
                             void* user_data) {
    auto* tag_processor = static_cast<TagProcessor*>(GetTagProcessor());
    const u32 max_line_num = calcMaxLineNum_();

    if (!isWordwrapOn_()) {
        return tag_processor->preProcess(out->getBuffer(), out_length, out_char_num,
                                         out->getBufferSize(), string, length, page, max_line_num,
                                         a7, user_data);
    }

    sead::WFixedSafeString<cPreprocessBufferSize> buffer;
    u32 buffer_length = 0;
    const s32 result = tag_processor->preProcess(buffer.getBuffer(), &buffer_length, out_char_num,
                                                 buffer.getBufferSize(), string, length, page,
                                                 max_line_num, a7, user_data);

    nn::font::TextWriterBase<u16> writer;
    SetupTextWriter(&writer);
    writer.SetWidthLimit(GetSize().width);
    WordWrapCallback callback(&writer);
    nn::font::WordWrapConfig config;
    config.maxLineCount = max_line_num;
    nn::font::WordWrapping::CalculateWordWrapping(
        out_length, reinterpret_cast<u16*>(out->getBuffer()), out->getBufferSize(),
        ToU16(buffer.cstr()), buffer_length, callback, config);
    return result;
}

inline f32 TextBoxEx::calcTextWidth_() {
    if (GetStringLength() == 0 || !GetFont())
        return 0.0f;

    nn::font::TextWriterBase<u16> writer;
    SetupTextWriter(&writer);
    writer.ResetWidthLimit();
    return writer.CalculateStringWidth(GetString(), GetStringLength());
}

void TextBoxEx::adjustText_(LayoutEx* layout) {
    if (GetStringLength() == 0 || !GetFont())
        return;

    f32 min_scale = 0.0f;
    if (!getTextAdjustMinScale_(&min_scale))
        return;

    if (!layout && IsLocationAdjust()) {
        // Restore the original size.
        const auto* data = FindExtUserDataByName("TextScaleOn");
        nn::ui2d::Size size = GetFontSize();
        if (data && data->GetCount() == 2) {
            size.width = GetFont()->GetWidth() * data->GetFloatArray()[1];
        } else {
            const f32 font_width = GetFont()->GetWidth();
            size.width = font_width * (size.height / GetFont()->GetHeight());
        }
        SetFontSize(size);
    }

    const f32 text_width = calcTextWidth_();
    if (text_width > GetSize().width) {
        const f32 scale = sead::Mathf::max(GetSize().width / text_width, min_scale);
        nn::ui2d::Size size = GetFontSize();
        size.width = scale * size.width;
        SetFontSize(size);
        SetLocationAdjust(true);
    }
}

bool TextBoxEx::getTextAdjustMinScale_(f32* scale) {
    const auto* data = FindExtUserDataByName("TextScaleOn");
    if (!data)
        return false;
    if (scale)
        *scale = data->GetFloatArray()[0];
    return true;
}

bool TextBoxEx::isWordwrapOn_() {
    const auto* data = FindExtUserDataByName("WordwrapOn");
    return data && data->GetIntArray()[0] != 0;
}

bool TextBoxEx::isTextChangeOn_() const {
    if (GetTextId() && GetTextId()[0] == '@')
        return true;
    return false;
}

bool TextBoxEx::getLetterAnimSpeed_(f32* speed) {
    const auto* data = FindExtUserDataByName("LetterAnimOn");
    if (!data)
        return false;
    if (speed)
        *speed = data->GetFloatArray()[0];
    return true;
}

void TextBoxEx::createLetterAnimControl_(ControlList* controls, LayoutEx* layout) {
    f32 speed;
    if (!getLetterAnimSpeed_(&speed))
        return;

    auto* control = nn::ui2d::Layout::AllocateAndConstruct<LetterAnimControl>();
    control->initialize(GetNwAllocatorHeap(), this, layout);
    control->setSpeed(speed);
    controls->push_back(*control);
}

const u16* TextBoxEx::WordWrapCallback::GetLineBreakLimit(const u16* str, const u16* str_end) {
    return mWriter->FindPosOfWidthLimit(str, str_end - str);
}

}  // namespace eui
