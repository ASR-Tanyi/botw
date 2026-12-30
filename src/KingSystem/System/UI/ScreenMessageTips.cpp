#include "KingSystem/System/UI/ScreenMessageTips.h"
#include <eui/euiAnimator.h>
#include <eui/euiMessageSet.h>
#include <eui/euiMessageString.h>
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/System/UIGlue.h"

namespace ksys::ui {

ScreenMessageTips::ScreenMessageTips() = default;

ScreenMessageTips::~ScreenMessageTips() = default;

static bool isJumpButtonChanged() {
    bool value = false;
    gdt::Manager::instance()->getParam().get().getBool(&value, "JumpButtonChange");
    return value;
}

// NON_MATCHING: swapped operands of an orr
bool ScreenMessageTips::setTip(TipType type, const eui::MessageSet* messages,
                               const sead::SafeString& label) {
    if (!messages->tryFindMessage(label.cstr()).getText())
        return false;

    mType = type;
    mContents.setTip(type, messages, label);

    mCloseButtonMask = 3;
    u32 mask;
    switch (type) {
    case TipType::Squat:
        mask = 0x80;
        break;
    case TipType::Pause:
    case TipType::Quest:
    case TipType::SystemMenu:
        mask = 0x400;
        break;
    case TipType::Attack:
    case TipType::JumpAttack:
        mask = 0x10;
        break;
    case TipType::Attention:
    case TipType::Shield:
        mask = 4;
        break;
    case TipType::Parashawl:
        mask = isJumpButtonChanged() ? 2 : 8;
        break;
    case TipType::PadMenu:
        mask = 0x200;
        break;
    case TipType::Whistle:
        mask = 0x20000;
        break;
    case TipType::ItemUse:
        mask = 0x2000;
        break;
    default:
        return true;
    }
    mCloseButtonMask = mask | mCloseButtonMask;
    return true;
}

bool ScreenMessageTips::requestClose(TipType type) {
    if (type == TipType::Amiibo || type == TipType::AmiiboFirst) {
        if (type == TipType::Amiibo && mType == TipType::AmiiboFirst)
            mCloseRequestType = TipType::AmiiboFirst;
        else if (mType == type)
            mCloseRequestType = type;
        return mCloseRequestType != TipType::Num;
    }
    return false;
}

void ScreenMessageTips::onInitialize_(sead::Heap* heap) {
    mContents.initialize(findPartsLayout_("Pa_Tips_00"));
    auto* amiibo_layout = findPartsLayout_("Pa_TipsAmiibo_00");
    mContents.initializeAmiibo(amiibo_layout, mLayout->createAnimatorAuto("Type", false));

    mButtonLayout = findPartsLayout_("Pa_ABtn_00");
    if (mButtonLayout) {
        mButtonDecideAnimator = mButtonLayout->tryCreateAnimatorAutoWithWarning("DecideOut", true);
    }
}

/// @return whether the tip explains how to open the menu.
static bool isMenuTip(TipType type) {
    switch (type) {
    case TipType::Pause:
    case TipType::Quest:
    case TipType::SystemMenu:
        return true;
    default:
        return false;
    }
}

void ScreenMessageTips::onUpdate_() {
    if (isMenuTip(mType)) {
        switch (mType) {
        case TipType::Quest:
            sub_7100EDC470();
            break;
        case TipType::Pause:
            sub_7100EDC458();
            break;
        case TipType::SystemMenu:
            sub_7100EDC488();
            break;
        default:
            break;
        }
    }

    if (!isOpened())
        return;

    if (mButtonLayout && !mIsButtonShown) {
        mButtonLayout->startAnimOpenImpl_(false, eui::LayoutEx::OpenAnim_Play, true);
        mIsButtonShown = true;
    }

    if (!isTrig(mCloseButtonMask) && mType != mCloseRequestType)
        return;

    if (isMenuTip(mType)) {
        if (isTrig(0x400))
            requestPouchMenuOpen();
    } else if (mType == TipType::PadMenu) {
        if (isTrig(0x200))
            requestItemMenuOpen();
    }

    if (mButtonLayout && mButtonDecideAnimator) {
        mButtonLayout->startAnimOpenImpl_(false, eui::LayoutEx::OpenAnim_Skip, true);
        mButtonDecideAnimator->PlayAuto(1.0);
    }
    close(CloseOption_1);
}

void ScreenMessageTips::doDraw_(const eui::DrawInfoEx::RenderBufferInfo* info) {
    ScreenBaseEx::doDraw_(info);
}

void ScreenMessageTips::onOpenStart_() {
    if (mButtonLayout) {
        if (mButtonDecideAnimator)
            mButtonDecideAnimator->StopAtMin();
        mButtonLayout->startAnimCloseImpl_(false, true);
    }
    mIsButtonShown = false;
}

void ScreenMessageTips::onCloseStart_() {
    mType = TipType::Num;
}

const char* ScreenMessageTips::getLayoutName_() const {
    return "MessageTips_00";
}

void ScreenMessageTips::sub_71010A8B08(const sead::SafeString& file,
                                       const sead::SafeString& label) {}

}  // namespace ksys::ui
