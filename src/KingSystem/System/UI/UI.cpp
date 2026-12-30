#include "KingSystem/System/UI/UI.h"
#include <eui/euiMessageMgr.h>
#include <eui/euiMessageSet.h>
#include <eui/euiMessageString.h>
#include <eui/euiScreenMgr.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Sound/sndSoundMgr.h"
#include "KingSystem/System/UI/ScreenDemoMessage.h"
#include "KingSystem/System/UI/ScreenErrorViewer.h"
#include "KingSystem/System/UI/ScreenId.h"
#include "KingSystem/System/UI/ScreenMainDungeon.h"
#include "KingSystem/System/UI/ScreenMessage3D.h"
#include "KingSystem/System/UI/ScreenMessageDialog.h"
#include "KingSystem/System/UI/ScreenMessageTips.h"
#include "KingSystem/System/UIGlue.h"

namespace ksys::ui {

SEAD_SINGLETON_DISPOSER_IMPL(UI)

static eui::Screen* getScreen(ScreenId id) {
    return eui::ScreenMgr::instance()->getScreen(id);
}

template <typename T>
static T* getScreen(ScreenId id) {
    return sead::DynamicCast<T>(getScreen(id));
}

UI::~UI() = default;

void UI::init() {
    gdt::Manager::instance()->getParam().get().getBool2(&mIsMessage3DEnabled, "BalloonTextOnOff");
}

bool UI::isMessageDialogOpen() const {
    const auto* dialog = getMessageDialog();
    return dialog && !dialog->isClosed();
}

ScreenMessageDialog* UI::getMessageDialog() const {
    auto* dialog = getScreen<ScreenMessageDialog>(ScreenId_MessageSp);
    if (!dialog)
        dialog = getScreen<ScreenMessageDialog>(ScreenId_MessageSp_NoTop);
    if (!dialog)
        dialog = getScreen<ScreenMessageDialog>(ScreenId_MessageDialog);
    return dialog;
}

bool UI::isMessage3DOpen() const {
    const auto* screen = getScreen<ScreenMessage3D>(ScreenId_Message3D);
    return screen && !screen->isClosed();
}

bool UI::hasMessage3DBalloon(act::Actor* actor) const {
    const auto* screen = getScreen<ScreenMessage3D>(ScreenId_Message3D);
    if (!screen)
        return false;
    return screen->hasBalloon(actor);
}

bool UI::isDemoMessageOpen() const {
    const auto* screen = getScreen(ScreenId_DemoMessage);
    return screen && !screen->isClosed();
}

bool UI::isMessageTipsOpen() const {
    const auto* screen = getScreen(ScreenId_MessageTips);
    return screen && !screen->isClosed();
}

bool UI::isMessageDialogStateClosed() const {
    const auto* dialog = getMessageDialog();
    return dialog && dialog->getState() == ScreenMessageDialog::State::Closed;
}

bool UI::isMessageDialogEnding() const {
    const auto* dialog = getMessageDialog();
    return dialog && dialog->isEnding();
}

bool UI::isMessageGetOpen() const {
    const auto* screen = getScreen(ScreenId_MessageGet);
    return screen && !screen->isClosed();
}

bool UI::isMainDungeonTitleEnd() const {
    const auto* screen = getScreen<ScreenMainDungeon>(ScreenId_MainDungeon);
    return screen && screen->isTitleEnd();
}

bool UI::isMainDungeonMessageEnd() const {
    const auto* screen = getScreen<ScreenMainDungeon>(ScreenId_MainDungeon);
    return screen && screen->isMessageEnd();
}

bool UI::isMainDungeonLocationNameEnd() const {
    const auto* screen = getScreen<ScreenMainDungeon>(ScreenId_MainDungeon);
    return screen && screen->isLocationNameEnd();
}

static ScreenMessageDialog::ViewType getMessageDialogViewType(act::Actor* actor, bool no_top) {
    using ViewType = ScreenMessageDialog::ViewType;
    if (!actor)
        return no_top ? ViewType::_5 : ViewType::Normal;
    if (act::hasTag(actor, act::tags::Unk_0x09405F8A))
        return ViewType::_1;
    if (act::hasTag(actor, act::tags::Unk_0xEF748738))
        return ViewType::_2;
    if (act::hasTag(actor, act::tags::Unk_0x81BB74BD))
        return ViewType::_4;
    return act::hasTag(actor, act::tags::Unk_0xA4D26234) ? ViewType::_3 : ViewType::Normal;
}

static ScreenId getMessageSpScreenId(bool no_top) {
    if (no_top)
        return ScreenId_MessageSp_NoTop;
    return ScreenId_MessageSp;
}

// NON_MATCHING: branching (the screen ID for characters with Unk_0x09405F8A)
bool UI::openMessageDialog(const sead::SafeString& file, const sead::SafeString& label,
                           act::Actor* actor, s32 a4, bool no_top, bool a6, f32 a7) {
    const auto view_type = getMessageDialogViewType(actor, no_top);
    ScreenId screen_id = ScreenId_MessageDialog;
    switch (view_type) {
    case ScreenMessageDialog::ViewType::_3:
    case ScreenMessageDialog::ViewType::_4:
    case ScreenMessageDialog::ViewType::_5:
        screen_id = getMessageSpScreenId(no_top);
        break;
    default:
        break;
    }

    createAndLoadScreenIfNeeded(screen_id, nullptr);
    auto* dialog = getScreen<ScreenMessageDialog>(screen_id);
    if (!dialog)
        return false;

    switch (dialog->setMessage(file, label)) {
    case ScreenMessageDialog::Result::Ok:
        dialog->set5e4(a7);
        dialog->set718(a4);
        dialog->setActor(actor);
        dialog->startActorAnimation();
        dialog->updateMouthType();
        dialog->set76c(a6);
        dialog->setPlacedItemStockNum(mIsItemPlaced, mPlacedItemStockNum);
        initMessageDialogName_(dialog, actor, s32(view_type));

        if (dialog->isClosed()) {
            dialog->open(eui::Screen::OpenOption_1);
        } else if (dialog->isClosing()) {
            dialog->open(eui::Screen::OpenOption_1);
            dialog->start();
        } else if (dialog->isOpening() || dialog->isOpened()) {
            dialog->start();
        }
        mTalkActor = actor;
        mSelectedChoice = -1;
        mTradeItemNum = -1;
        return true;
    case ScreenMessageDialog::Result::MessageNotFound:
        dialog->close(eui::Screen::CloseOption_1);
        break;
    case ScreenMessageDialog::Result::MessageSetNotFound:
        dialog->close(eui::Screen::CloseOption_1);
        break;
    }
    return false;
}

void UI::initMessageDialogName_(ScreenMessageDialog* dialog, act::Actor* actor, s32 view_type) {
    eui::MessageString name;
    if (actor && !act::hasTag(actor, act::tags::Unk_0x2A2D0822)) {
        sead::SafeString actor_name = actor->getName();
        act::getSameGroupActorName(&actor_name, actor);
        const char* profile;
        act::InfoData::instance()->getActorProfile(&profile, actor_name.cstr());

        sead::FixedSafeString<256> buffer;
        buffer.format("ActorType/%s", profile);
        if (const auto* messages = eui::MessageMgr::instance()->getMessageSet(buffer)) {
            buffer.format("%s_Name", actor_name.cstr());
            name = messages->tryFindMessage(buffer.cstr());
        }
    }
    dialog->setName(ScreenMessageDialog::ViewType(view_type), name);
}

void UI::openDemoMessage(const sead::SafeString& file, const sead::SafeString& label) {
    createAndLoadScreenIfNeeded(ScreenId_DemoMessage, nullptr);
    auto* screen = getScreen<ScreenDemoMessage>(ScreenId_DemoMessage);
    if (!screen)
        return;

    switch (screen->setMessage(file, label)) {
    case ScreenDemoMessage::Result::Ok:
        if (!screen->isClosed())
            screen->requestUpdateMessage();
        screen->open(eui::Screen::OpenOption_1);
        break;
    case ScreenDemoMessage::Result::MessageNotFound:
        screen->close(eui::Screen::CloseOption_1);
        break;
    case ScreenDemoMessage::Result::MessageSetNotFound:
        screen->close(eui::Screen::CloseOption_1);
        break;
    }
}

bool UI::openMessage3D(const sead::SafeString& file, const sead::SafeString& label,
                       act::Actor* actor, bool a4, f32 a5) {
    auto* screen = getScreen<ScreenMessage3D>(ScreenId_Message3D);
    if (!screen)
        return false;
    if (screen->setMessage(file, label) != ScreenMessage3D::Result::Ok)
        return false;

    if (mIsMessage3DEnabled)
        screen->openBalloon(actor, a5, a4);
    snd::SoundMgr::instance()->get48()->sub_710105598C(file, label, -1, actor);
    return true;
}

void UI::openMessageTips(const sead::SafeString& file, const sead::SafeString& label,
                         TipType type) {
    createAndLoadScreenIfNeeded(ScreenId_MessageTips, nullptr);
    auto* screen = getScreen<ScreenMessageTips>(ScreenId_MessageTips);
    if (!screen)
        return;

    if (type < TipType::Num) {
        if (const auto* messages = eui::MessageMgr::instance()->getMessageSet(file)) {
            screen->sub_71010A8B08(file, label);
            if (screen->setTip(type, messages, label))
                screen->open(eui::Screen::OpenOption_1);
            else
                screen->close(eui::Screen::CloseOption_1);
            return;
        }
    }
    screen->close(eui::Screen::CloseOption_1);
}

void UI::openMessageGet(const sead::SafeString& name) {
    createAndLoadScreenIfNeeded(ScreenId_MessageGet, nullptr);
    mMessageGetName = name;
    if (auto* screen = getScreen(ScreenId_MessageGet))
        screen->open(eui::Screen::OpenOption_1);
}

void UI::openMainDungeonLocationName(const sead::SafeString& title_file,
                                     const sead::SafeString& title_label,
                                     const sead::SafeString& sub_text_file,
                                     const sead::SafeString& sub_text_label) {
    auto* screen = getScreen<ScreenMainDungeon>(ScreenId_MainDungeon);
    if (!screen) {
        createAndLoadScreenIfNeeded(ScreenId_MainDungeon, nullptr);
        screen = getScreen<ScreenMainDungeon>(ScreenId_MainDungeon);
        if (!screen)
            return;
    }

    switch (screen->setTitle(title_file, title_label, sub_text_file, sub_text_label)) {
    case ScreenMainDungeon::Result::Ok:
        screen->openLocationName();
        break;
    case ScreenMainDungeon::Result::MessageSetNotFound:
        screen->close(eui::Screen::CloseOption_1);
        break;
    case ScreenMainDungeon::Result::MessageNotFound:
        screen->close(eui::Screen::CloseOption_1);
        break;
    case ScreenMainDungeon::Result::SubTextMessageSetNotFound:
        screen->close(eui::Screen::CloseOption_1);
        break;
    case ScreenMainDungeon::Result::SubTextMessageNotFound:
        screen->close(eui::Screen::CloseOption_1);
        break;
    }
}

// NON_MATCHING: swapped operands of a comparison
void UI::closeMessageDialog(act::Actor* actor) {
    if (!actor || !mTalkActor || actor == mTalkActor) {
        if (auto* dialog = getMessageDialog()) {
            dialog->close(eui::Screen::CloseOption_1);
            snd::SoundMgr::instance()->get48()->sub_7101055B44();
        }
    }
}

void UI::closeMessage3D(act::Actor* actor, bool reset) {
    if (auto* screen = getScreen<ScreenMessage3D>(ScreenId_Message3D)) {
        screen->closeBalloon(actor, reset);
        snd::SoundMgr::instance()->get48()->sub_7101055B44();
    }
}

void UI::closeAllMessage3D(bool reset) {
    if (auto* screen = getScreen<ScreenMessage3D>(ScreenId_Message3D))
        screen->closeAllBalloons(reset);
}

void UI::closeDemoMessage() {
    if (auto* screen = getScreen<ScreenDemoMessage>(ScreenId_DemoMessage)) {
        screen->skipPages();
        screen->close(eui::Screen::CloseOption_1);
    }
}

void UI::closeMessageTips() {
    if (auto* screen = getScreen<ScreenMessageTips>(ScreenId_MessageTips))
        screen->close(eui::Screen::CloseOption_1);
}

void UI::closeMessageGet() {
    if (auto* screen = getScreen(ScreenId_MessageGet))
        screen->close(eui::Screen::CloseOption_1);
}

void UI::closeErrorViewer() {
    if (mErrorState != ErrorState::OpenWithoutButton)
        return;
    if (auto* screen = getScreen<ScreenErrorViewer>(ScreenId_ErrorViewer))
        screen->close(eui::Screen::CloseOption_1);
}

bool UI::isErrorViewerClosed() const {
    switch (mErrorState) {
    case ErrorState::Closed:
    case ErrorState::Confirmed:
    case ErrorState::_5:
    case ErrorState::LeftButton:
    case ErrorState::RightButton:
        return true;
    default:
        return false;
    }
}

void UI::resetErrorState() {
    if (isErrorViewerClosed())
        mErrorState = ErrorState::None;
}

void UI::goToNextDemoMessagePage() {
    if (auto* screen = getScreen<ScreenDemoMessage>(ScreenId_DemoMessage))
        screen->goToNextPage();
}

s32 UI::getSelectedChoice() const {
    const auto* dialog = getMessageDialog();
    return dialog ? dialog->getSelectedChoice() : mSelectedChoice;
}

void UI::setPlacedItemStockNum(bool is_placed, s32 num) {
    if (is_placed && num < 1)
        num = 1;
    mIsItemPlaced = is_placed;
    mPlacedItemStockNum = num;
    if (auto* dialog = getMessageDialog())
        dialog->setPlacedItemStockNum(is_placed, num);
}

s32 UI::getTradeItemNum() const {
    const auto* dialog = getMessageDialog();
    return dialog ? dialog->getTradeItemNum() : mTradeItemNum;
}

f32 UI::getRubyScale() const {
    return 0.53;
}

f32 UI::getRubyBaseLineOffset() const {
    return -3.0;
}

bool UI::getMessageDialogMessage(TalkMessage* message) const {
    const auto* dialog = getMessageDialog();
    if (!dialog || dialog->isClosed())
        return false;

    message->file = dialog->getMessageFile();
    message->label = dialog->getMessageLabel();
    message->actor = dialog->getActor();
    return true;
}

s32 UI::getMessageDialogChoices(sead::SafeArray<TalkMessage, 4>* choices) const {
    const auto* dialog = getMessageDialog();
    if (!dialog)
        return 0;

    const s32 num = dialog->getChoiceNum();
    for (s32 i = 0; i < num; ++i) {
        const u16 label = dialog->getChoiceLabel(i);
        auto& choice = (*choices)[i];
        choice.file = dialog->getMessageFile();
        choice.label.format("%04d", label);
        choice.actor = nullptr;
    }
    return num;
}

s32 UI::sub_71010A7520() const {
    return 0;
}

bool UI::getDemoMessage(TalkMessage* message) const {
    const auto* screen = getScreen<ScreenDemoMessage>(ScreenId_DemoMessage);
    if (!screen || screen->isClosed())
        return false;

    message->file = screen->getMessageFile();
    message->label = screen->getMessageLabel();
    return true;
}

void UI::openMainDungeonMessage(const sead::SafeString& file, const sead::SafeString& label,
                                const sead::SafeString& sub_text_file,
                                const sead::SafeString& sub_text_label, bool is_title) {
    auto* screen = getScreen<ScreenMainDungeon>(ScreenId_MainDungeon);
    if (!screen) {
        createAndLoadScreenIfNeeded(ScreenId_MainDungeon, nullptr);
        screen = getScreen<ScreenMainDungeon>(ScreenId_MainDungeon);
        if (!screen)
            return;
    }

    const auto result = is_title ? screen->setTitle(file, label, sub_text_file, sub_text_label) :
                                   screen->setMessage(file, label);
    switch (result) {
    case ScreenMainDungeon::Result::Ok:
        if (is_title) {
            screen->openTitle();
        } else {
            screen->openMessage();
            snd::SoundMgr::instance()->get48()->sub_7101055CA8(file, label, -1);
        }
        break;
    case ScreenMainDungeon::Result::MessageSetNotFound:
        screen->close(eui::Screen::CloseOption_1);
        break;
    case ScreenMainDungeon::Result::MessageNotFound:
        screen->close(eui::Screen::CloseOption_1);
        break;
    case ScreenMainDungeon::Result::SubTextMessageSetNotFound:
        screen->close(eui::Screen::CloseOption_1);
        break;
    case ScreenMainDungeon::Result::SubTextMessageNotFound:
        screen->close(eui::Screen::CloseOption_1);
        break;
    }
}

void UI::sub_71010A7994(bool x) {
    if (auto* dialog = getMessageDialog())
        dialog->sub_71010B34A0(x);
}

}  // namespace ksys::ui
