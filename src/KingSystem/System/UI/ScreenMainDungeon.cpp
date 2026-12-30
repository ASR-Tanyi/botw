#include "KingSystem/System/UI/ScreenMainDungeon.h"
#include <eui/euiCapturePane.h>
#include <eui/euiMessageMgr.h>
#include <eui/euiMessageSet.h>
#include <eui/euiTagProcessor.h>
#include <prim/seadStringUtil.h>
#include "Game/UI/uiUtils.h"
#include "KingSystem/Sound/sndBgmGroup.h"
#include "KingSystem/Sound/sndSoundMgr.h"
#include "KingSystem/Sound/sndUtil.h"

namespace ksys::ui {

ScreenMainDungeon::ScreenMainDungeon() = default;

ScreenMainDungeon::~ScreenMainDungeon() = default;

const char* ScreenMainDungeon::getLayoutName_() const {
    return "MainDungeon_00";
}

ScreenMainDungeon::Result ScreenMainDungeon::setTitle(const sead::SafeString& title_file,
                                                      const sead::SafeString& title_label,
                                                      const sead::SafeString& sub_text_file,
                                                      const sead::SafeString& sub_text_label) {
    const auto* messages = eui::MessageMgr::instance()->getMessageSet(title_file);
    if (!messages)
        return Result::MessageSetNotFound;

    mTitle.string = messages->tryFindMessage(title_label.cstr());
    mTitle.file = title_file;
    mTitle.label = title_label;
    if (!mTitle.string.getText())
        return Result::MessageNotFound;

    messages = eui::MessageMgr::instance()->getMessageSet(sub_text_file);
    if (!messages)
        return Result::SubTextMessageSetNotFound;

    sead::FixedSafeString<128> name;
    sead::StringUtil::convertSjisToUtf8(name.getBuffer(), name.getBufferSize(),
                                        sub_text_label.cstr(), -1);
    const sead::FormatFixedSafeString<128> label("%s_sub", name.cstr());
    mSubText.string = messages->tryFindMessage(label.cstr());
    mSubText.file = sub_text_file;
    mSubText.label = label;
    return mSubText.string.getText() ? Result::Ok : Result::SubTextMessageNotFound;
}

ScreenMainDungeon::Result ScreenMainDungeon::setMessage(const sead::SafeString& file,
                                                        const sead::SafeString& label) {
    const auto* messages = eui::MessageMgr::instance()->getMessageSet(file);
    if (!messages)
        return Result::MessageSetNotFound;

    mMessage.string = messages->tryFindMessage(label.cstr());
    mMessage.file = file;
    mMessage.label = label;
    return mMessage.string.getText() ? Result::Ok : Result::MessageNotFound;
}

void ScreenMainDungeon::openMessage() {
    mMessageState = State::Start;
    open(OpenOption_1);
}

void ScreenMainDungeon::openTitle() {
    if (mLocationNameState != State::End)
        return;
    mTitleState = State::Start;
    open(OpenOption_1);
}

void ScreenMainDungeon::openLocationName() {
    if (mTitleState != State::End)
        return;
    mLocationNameState = State::Start;
    open(OpenOption_1);
}

void ScreenMainDungeon::onInitialize_(sead::Heap* heap) {
    mMessageState = State::End;
    mTitleState = State::End;
    mMessageLayout = findPartsLayout_("Pa_Message_00");
    mTitleLayout = findPartsLayout_("Pa_Title_00");
    mLocationNameLayout = findPartsLayout_("Pa_LocationNameS_00");

    mMessageTagProcessor = ScreenBaseEx::doCreateTagProcessor_(heap);
    mMessageTagProcessor->setRubyEnabled(true);
    mMessageLayout->SetTagProcessor(mMessageTagProcessor);

    mMessageCapturePane = uking::ui::findCapturePane(mMessageLayout, "N_Capture_00");
    mMessageCapturePane1 = uking::ui::findCapturePane(mMessageLayout, "N_Capture_01");
    mTitleCapturePane = uking::ui::findCapturePane(mTitleLayout, "N_Capture_00");
    mLocationNameCapturePane = uking::ui::findCapturePane(mLocationNameLayout, "N_Capture_00");
}

eui::TagProcessor* ScreenMainDungeon::doCreateTagProcessor_(sead::Heap* heap) {
    return ScreenBaseEx::doCreateTagProcessor_(heap);
}

void ScreenMainDungeon::onUpdate_() {
    switch (mMessageState) {
    case State::ShowPage:
    case State::ShowLastPage:
        if (mMessageLayout->getAnimState() != eui::LayoutEx::AnimState_Opened)
            break;
        if (mMessageState == State::ShowPage) {
            bool has_next_page = false;
            mMessageLayout->setMessageStringForEachIdWithPage("T_Text_00", mMessage.string,
                                                              &has_next_page, mPage, true, nullptr);
            mMessageLayout->startAnimCloseImpl_(false, true);
            mMessageLayout->startAnimOpenImpl_(false, eui::LayoutEx::OpenAnim_Play, true);
            snd::SoundMgr::instance()->get48()->sub_7101055CA8(mMessage.file, mMessage.label,
                                                               mPage);
            if (mMessageCapturePane)
                mMessageCapturePane->requestCapture();
            if (mMessageCapturePane1)
                mMessageCapturePane1->requestCapture();
            if (has_next_page) {
                ++mPage;
                mMessageState = State::ShowPage;
            } else {
                mMessageState = State::ShowLastPage;
            }
        } else {
            mMessageState = State::End;
        }
        break;
    case State::Start: {
        bool has_next_page = false;
        mMessageLayout->setMessageStringForEachIdWithPage("T_Text_00", mMessage.string,
                                                          &has_next_page, 0, true, nullptr);
        mMessageLayout->startAnimCloseImpl_(false, true);
        mMessageLayout->startAnimOpenImpl_(false, eui::LayoutEx::OpenAnim_Play, true);
        snd::SoundMgr::instance()->get48()->sub_7101055CA8(mMessage.file, mMessage.label, 0);
        if (mMessageCapturePane)
            mMessageCapturePane->requestCapture();
        if (mMessageCapturePane1)
            mMessageCapturePane1->requestCapture();
        if (has_next_page) {
            mPage = 1;
            mMessageState = State::ShowPage;
        } else {
            mMessageState = State::ShowLastPage;
        }
        if (mTitleLayout->getAnimState() != eui::LayoutEx::AnimState_Opened)
            mTitleLayout->startAnimOpenImpl_(false, eui::LayoutEx::OpenAnim_Skip, true);
        break;
    }
    case State::End:
        break;
    }

    switch (mTitleState) {
    case State::Start:
        mTitleLayout->setMessageStringForEachId("T_Text_00", mTitle.string, true, nullptr);
        mTitleLayout->setMessageStringForEachId("T_BigText_00", mSubText.string, true, nullptr);
        mTitleLayout->startAnimCloseImpl_(false, true);
        mTitleLayout->startAnimOpenImpl_(false, eui::LayoutEx::OpenAnim_Play, true);
        if (mTitleCapturePane)
            mTitleCapturePane->requestCapture();
        mTitleState = State::ShowLastPage;
        if (auto* shrine_group = snd::getShrineBgmGroup())
            shrine_group->sub_7100FFA610();
        else if (auto* test_group = snd::getTestOfStrengthBgmGroup())
            test_group->sub_7100FF9FA8();
        else if (auto* tutorial_group = snd::getTutorialDungeonBgmGroup())
            tutorial_group->sub_7100FFC9D4();
        break;
    case State::ShowPage:
    case State::ShowLastPage:
        if (mTitleLayout->getAnimState() != eui::LayoutEx::AnimState_Opened)
            break;
        if (auto* shrine_group = snd::getShrineBgmGroup())
            shrine_group->sub_7100FFA72C();
        else if (auto* test_group = snd::getTestOfStrengthBgmGroup())
            test_group->sub_7100FFA0C4();
        else if (auto* tutorial_group = snd::getTutorialDungeonBgmGroup())
            tutorial_group->sub_7100FFCA70();
        mTitleState = State::End;
        break;
    case State::End:
        break;
    }

    switch (mLocationNameState) {
    case State::Start:
        mLocationNameLayout->setMessageStringForEachId("T_HokoraName_00", mTitle.string, true,
                                                       nullptr);
        mLocationNameLayout->setMessageStringForEachId("T_BigText_00", mSubText.string, true,
                                                       nullptr);
        mLocationNameLayout->startAnimCloseImpl_(false, true);
        mLocationNameLayout->startAnimOpenImpl_(false, eui::LayoutEx::OpenAnim_Play, true);
        if (mLocationNameCapturePane)
            mLocationNameCapturePane->requestCapture();
        mLocationNameState = State::ShowLastPage;
        break;
    case State::ShowPage:
    case State::ShowLastPage:
        if (mLocationNameLayout->getAnimState() == eui::LayoutEx::AnimState_Opened)
            mLocationNameState = State::End;
        break;
    case State::End:
        break;
    }

    if (isMessageEnd() && isTitleEnd() && isLocationNameEnd())
        close(CloseOption_1);
}

void ScreenMainDungeon::onCloseEnd_() {
    mMessageLayout->startAnimCloseImpl_(false, true);
    mTitleLayout->startAnimCloseImpl_(false, true);
    mLocationNameLayout->startAnimCloseImpl_(false, true);
}

}  // namespace ksys::ui
