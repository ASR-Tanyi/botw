#include "KingSystem/System/UI/ScreenMessageDialog.h"
#include <eui/euiAnimator.h>
#include <eui/euiMessageMgr.h>
#include <eui/euiMessageSet.h>
#include <eui/euiMessageTag.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Sound/sndSoundMgr.h"
#include "KingSystem/Sound/sndUtil.h"
#include "KingSystem/System/UI/TagProcessor.h"
#include "KingSystem/System/UI/UI.h"
#include "KingSystem/System/UIGlue.h"

namespace ksys::ui {

ScreenMessageDialog::ScreenMessageDialog(bool is_special)
    : mAppTagDelegate(this, &ScreenMessageDialog::handleAppTag_),
      mFlagDelegate(this, &ScreenMessageDialog::isFlagOn_),
      mItemNameDelegate(this, &ScreenMessageDialog::getItemName_), mIsSpecial(is_special) {}

bool ScreenMessageDialog::isFlagOn_(const char16* name, u16 length) {
    bool value = false;
    sead::FixedSafeString<64> flag_name;
    flag_name.convertFromWideCharString(name, length);
    if (!gdt::Manager::instance()->getParam().get().getBool(&value, flag_name))
        return false;
    return value;
}

// NON_MATCHING: the result of getCookEffectItemName is masked
bool ScreenMessageDialog::getItemName_(const TagInfo* tag, void* message) {
    if (tag->type == 7) {
        s32 effect = 0;
        const char* item = nullptr;
        if (gdt::Manager::instance()->getParam().get().getStr64(&item, "MsgDialogCookActorName") &&
            gdt::Manager::instance()->getParam().get().getS32(&effect, "MsgDialogCookEffect") &&
            !sead::SafeString(item).isEmpty()) {
            return getCookEffectItemName(item, effect, message);
        }
    }
    return false;
}

ScreenMessageDialog::Result ScreenMessageDialog::setMessage(const sead::SafeString& file,
                                                            const sead::SafeString& label) {
    const auto* messages = eui::MessageMgr::instance()->getMessageSet(file);
    if (!messages)
        return Result::MessageSetNotFound;

    mMessage = messages->tryFindMessage(label.cstr());
    mMessageFile = file;
    mMessageLabel = label;
    if (!mMessage.getText())
        return Result::MessageNotFound;

    const bool has_next_page = mLetterControl->changeText(mMessage, 0);
    if (mShadowLetterControl)
        mShadowLetterControl->changeText(mMessage, 0);

    if (auto* pane = findPane_("N_TextOut_00")) {
        const f32 offset = mMessageTagProcessor->isSmallText() ? mSmallTextOffset : 0.0f;
        pane->SetTranslateY(offset);
    }
    mSelectedChoice = -1;
    mNextPage = has_next_page ? 1 : -1;
    return Result::Ok;
}

s32 ScreenMessageDialog::getChoiceNum() const {
    return mLetterControl->getChoiceNum();
}

u16 ScreenMessageDialog::getChoiceLabel(s32 idx) const {
    return mLetterControl->getChoiceLabel(idx);
}

void ScreenMessageDialog::setName(ViewType type, const eui::MessageString& name) {
    mViewType = u8(type);
    if (mIsSpecial) {
        if (type == ViewType::_3)
            mNameAnimator->Stop(0.0);
        else if (type == ViewType::_4)
            mNameAnimator->Stop(1.0);
        else
            mNameAnimator->Stop(2.0);
    } else {
        if (type == ViewType::Normal || type == ViewType::_1) {
            if (name.getText()) {
                mLayout->setMessageStringForEachId("T_Name_00", name, true, nullptr);
                if (type == ViewType::Normal)
                    mNameAnimator->Stop(0.0);
                else
                    mNameAnimator->Stop(2.0);
            } else {
                if (type == ViewType::Normal)
                    mNameAnimator->Stop(1.0);
                else
                    mNameAnimator->Stop(3.0);
            }
        } else if (type == ViewType::_2) {
            mNameAnimator->Stop(4.0);
        }
    }
    requestCapture_();
}

void ScreenMessageDialog::setActor(act::Actor* actor) {
    mActor = actor;
    mActorLink.acquire(actor, false);
}

bool ScreenMessageDialog::isEnding() const {
    switch (mState) {
    case State::_6:
    case State::_7:
    case State::Closed:
        return true;
    default:
        return false;
    }
}

void ScreenMessageDialog::sub_71010B34A0(bool x) {
    _773 = x ? 1 : 2;
}

void ScreenMessageDialog::setPlacedItemStockNum(bool is_placed, s32 num) {
    if (is_placed) {
        mPlacedItemStockNum = num;
        mTradeItemNum = 1;
    } else {
        mPlacedItemStockNum = -1;
        mTradeItemNum = -1;
    }
}

eui::TagProcessor* ScreenMessageDialog::doCreateTagProcessor_(sead::Heap* heap) {
    return ScreenBaseEx::doCreateTagProcessor_(heap);
}

void ScreenMessageDialog::onButtonDownStart_(eui::AnimButton* button) {
    if (mState != State::_3)
        return;
    for (auto& other : mButtonGroup->GetButtonList())
        other.SetActive(false);
}

void ScreenMessageDialog::doDraw_(const eui::DrawInfoEx::RenderBufferInfo* info) {
    ScreenBaseEx::doDraw_(info);
}

void ScreenMessageDialog::onOpenEnd_() {}

}  // namespace ksys::ui
