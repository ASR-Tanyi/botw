#include "KingSystem/System/UI/TagProcessor.h"
#include <devenv/seadEnvUtil.h>
#include <eui/euiMessageTag.h>
#include <nn/font/font_TextWriterBase.h>
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/System/UI/UI.h"

namespace ksys::ui {

TagProcessor::TagProcessor(eui::MessageMgr* message_mgr, eui::FontMgr* font_mgr)
    : eui::TagProcessor(message_mgr, font_mgr) {
    mIsRubyEnabled = false;
}

s32 TagProcessor::preProcess(char16* out, u32* out_length, u32* out_char_num, u32 out_size,
                             const char16* str, u32 length, s32 page, u32 max_line_num,
                             bool ignore_line_feed, void* user_data) {
    PreProcessContext context;
    context.str = str;
    context.length = length;
    mIsSmallText = false;
    mHasColoredText = false;
    return eui::TagProcessor::preProcess(out, out_length, out_char_num, out_size, str, length, page,
                                         max_line_num, ignore_line_feed, &context);
}

f32 TagProcessor::getRubyScale_() const {
    return UI::instance()->getRubyScale();
}

f32 TagProcessor::getRubyBaseLinkOffset_() const {
    return UI::instance()->getRubyBaseLineOffset();
}

f32 TagProcessor::getRubyScaleMax_() const {
    return 0.67;
}

void TagProcessor::preProcessSystemTag_(const TagInfo* tag, char16* out, u32* out_length,
                                        u32* out_char_num, u32 out_size, const char16* str,
                                        u32 length, void* user_data) {
    auto* context = static_cast<PreProcessContext*>(user_data);
    const u16* params = static_cast<const u16*>(tag->getParams());

    switch (tag->type) {
    case eui::SystemTag_Size:
        if (*out_char_num == 0 && params[0] == 80)
            mIsSmallText = true;
        if (params[0] != 80)
            mIsSmallText = false;
        context->text_size = params[0];
        break;
    case eui::SystemTag_Color:
        if (params[0] == 3)
            mHasColoredText = true;
        break;
    default:
        break;
    }

    eui::TagProcessor::preProcessSystemTag_(tag, out, out_length, out_char_num, out_size, str,
                                            length, user_data);
}

TagProcessor::Operation TagProcessor::processPictFontProcessTag_(const TagInfo* tag,
                                                                 Context* context,
                                                                 nn::font::Rectangle* rect,
                                                                 const char16* next) {
    const auto operation = eui::TagProcessor::processPictFontProcessTag_(tag, context, rect, next);

    f32 offset;
    switch (sead::EnvUtil::getRegionLanguage().value()) {
    case sead::RegionLanguageID::KRko:
        offset = 0.08;
        break;
    case sead::RegionLanguageID::CNzh:
        offset = 0.06;
        break;
    case sead::RegionLanguageID::TWzh:
        offset = 0.08;
        break;
    default:
        return operation;
    }

    const f32 height = mPictFontScaleY * context->writer->GetFontHeight();
    if (*static_cast<const s16*>(tag->getParams()) == -1)
        context->writer->MoveCursorY(-(offset * height));
    else
        context->writer->MoveCursorY(offset * height);
    return operation;
}

f32 TagProcessor::getPictFontScale_() const {
    return mPictFontScale;
}

static bool isJumpButtonChanged() {
    bool value = false;
    if (!gdt::Manager::instance()->getParam().get().getBool2(&value, "JumpButtonChange"))
        return false;
    return value;
}

void TagProcessor::getPictFontCodeAndFont_(char16* code, u16* font, u8 idx) const {
    *font = 2;
    switch (idx) {
    case 0:
        *code = 0xe052;
        break;
    case 1:
        *code = 0xe050;
        break;
    case 2:
        *code = 0xe05a;
        break;
    case 3:
        *code = 0xe058;
        break;
    case 4:
        *code = 0xe05d;
        break;
    case 5:
        *code = 0xe055;
        break;
    case 6:
        *code = 0xe060;
        break;
    case 7:
        *code = 0xe061;
        break;
    case 8:
        *code = 0xe062;
        break;
    case 9:
        *code = 0xe063;
        break;
    case 10:
    case 11:
        *code = 0xe040;
        break;
    case 12:
    case 37:
        *code = isJumpButtonChanged() ? 0xe041 : 0xe042;
        break;
    case 13:
        *code = 0xe043;
        break;
    case 14:
    case 15:
        *code = 0xe046;
        break;
    case 16:
    case 17:
    case 18:
    case 19:
        *code = isJumpButtonChanged() ? 0xe042 : 0xe041;
        break;
    case 20:
        *code = 0xe044;
        break;
    case 21:
        *code = 0xe045;
        break;
    case 22:
        *code = 0xe047;
        break;
    case 23:
        *code = 0xe04b;
        break;
    case 24:
        *code = 0xe04c;
        break;
    case 25:
        *code = 0xe087;
        break;
    case 26:
        *code = 0xe088;
        break;
    case 27:
        *code = 0xe089;
        break;
    case 28:
        *code = 0xe08a;
        break;
    case 29:
        *code = 0xe08b;
        break;
    case 30:
        *code = 0xe08c;
        break;
    case 31:
        *code = 0xe08d;
        break;
    case 32:
        *code = 0xe08e;
        break;
    case 33:
        *code = 0xe05e;
        break;
    case 34:
        *code = 0xe05f;
        break;
    case 35:
        *code = 0xe054;
        break;
    case 36:
        *code = 0xe066;
        break;
    case 38:
        *code = 0xe042;
        break;
    default:
        *code = 0;
        break;
    }
}

}  // namespace ksys::ui
