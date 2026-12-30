#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>

namespace ksys::act {
class Actor;
}

namespace ksys::ui {

class ScreenMessageDialog;
enum class TipType;

/// Provides access to the screens that are used by the engine.
// TODO: incomplete
// The names of most functions are unofficial.
class UI : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(UI)
    UI() = default;
    virtual ~UI();

public:
    struct TalkMessage {
        /* 0x000 */ sead::FixedSafeString<256> file;
        /* 0x118 */ sead::FixedSafeString<256> label;
        /* 0x230 */ act::Actor* actor;
    };

    /// The state of the error viewer.
    enum class ErrorState {
        None = 0,
        Open = 1,
        /// The error cannot be closed by the player.
        OpenWithoutButton = 2,
        /// The error was closed by the game.
        Closed = 3,
        Confirmed = 4,
        _5 = 5,
        LeftButton = 6,
        RightButton = 7,
    };

    void init();

    bool isMessageDialogOpen() const;
    ScreenMessageDialog* getMessageDialog() const;
    bool isMessage3DOpen() const;
    bool hasMessage3DBalloon(act::Actor* actor) const;
    bool isDemoMessageOpen() const;
    bool isMessageTipsOpen() const;
    bool isMessageDialogStateClosed() const;
    bool isMessageDialogEnding() const;
    bool isMessageGetOpen() const;
    bool isMainDungeonTitleEnd() const;
    bool isMainDungeonMessageEnd() const;
    bool isMainDungeonLocationNameEnd() const;

    bool openMessageDialog(const sead::SafeString& file, const sead::SafeString& label,
                           act::Actor* actor, s32 a4, bool no_top, bool a6, f32 a7);
    void openDemoMessage(const sead::SafeString& file, const sead::SafeString& label);
    bool openMessage3D(const sead::SafeString& file, const sead::SafeString& label,
                       act::Actor* actor, bool a4, f32 a5);
    void openMessageTips(const sead::SafeString& file, const sead::SafeString& label, TipType type);
    void openMessageGet(const sead::SafeString& name);
    void openMainDungeonLocationName(const sead::SafeString& title_file,
                                     const sead::SafeString& title_label,
                                     const sead::SafeString& sub_text_file,
                                     const sead::SafeString& sub_text_label);

    /// @param actor  The dialog is only closed if it was opened for the actor (or if this is null).
    void closeMessageDialog(act::Actor* actor);
    void closeMessage3D(act::Actor* actor, bool reset);
    void closeAllMessage3D(bool reset);
    void closeDemoMessage();
    void closeMessageTips();
    void closeMessageGet();
    /// Closes the error viewer if it cannot be closed by the player.
    void closeErrorViewer();
    bool isErrorViewerClosed() const;
    void resetErrorState();
    void goToNextDemoMessagePage();

    s32 getSelectedChoice() const;
    void setPlacedItemStockNum(bool is_placed, s32 num);
    s32 getTradeItemNum() const;
    f32 getRubyScale() const;
    f32 getRubyBaseLineOffset() const;

    bool getMessageDialogMessage(TalkMessage* message) const;
    /// @return the number of choices.
    s32 getMessageDialogChoices(sead::SafeArray<TalkMessage, 4>* choices) const;
    s32 sub_71010A7520() const;
    bool getDemoMessage(TalkMessage* message) const;

    /// @param is_title  Whether the title or the message of a monk is shown.
    void openMainDungeonMessage(const sead::SafeString& file, const sead::SafeString& label,
                                const sead::SafeString& sub_text_file,
                                const sead::SafeString& sub_text_label, bool is_title);
    // 0x00000071010a7994
    void sub_71010A7994(bool x);

    void setErrorState(ErrorState state) { mErrorState = state; }

private:
    void initMessageDialogName_(ScreenMessageDialog* dialog, act::Actor* actor, s32 view_type);

    /// The value of the BalloonTextOnOff flag.
    /* 0x28 */ bool mIsMessage3DEnabled = true;
    /* 0x29 */ bool mIsItemPlaced = false;
    /* 0x30 */ act::Actor* mTalkActor = nullptr;
    /* 0x38 */ void* _38 = nullptr;
    /* 0x40 */ sead::FixedSafeString<64> mMessageGetName;
    // These are used if there is no message dialog.
    /* 0x98 */ s32 mSelectedChoice = -1;
    /* 0x9c */ s32 mTradeItemNum = -1;
    /* 0xa0 */ s32 mPlacedItemStockNum = -1;
    /* 0xa4 */ ErrorState mErrorState = ErrorState::None;
    /* 0xa8 */ f32 _a8 = 10.0;
};
static_assert(sizeof(UI) == 0xb0);

}  // namespace ksys::ui
