#pragma once

#include <eui/euiControlBase.h>
#include <nn/util/util_IntrusiveList.h>
#include <prim/seadBitFlag.h>
#include "KingSystem/Framework/frmStateMachine.h"

namespace eui {
class AnimButton;
class Animator;
}  // namespace eui

namespace sead {
class Heap;
}

namespace ksys::ui {

class ScreenBaseEx;

/// A part of a screen that is based on a parts layout. It can be opened and closed separately.
// The names of most functions are unofficial.
class Control : public eui::ControlBase {
public:
    NN_RUNTIME_TYPEINFO(eui::ControlBase)

    enum class State {
        Closed = 0,
        /// The control will be opened when it is updated.
        OpenRequested = 1,
        CloseRequested = 2,
        /// Like OpenRequested, but the animation is skipped.
        SkipOpenRequested = 3,
        SkipCloseRequested = 4,
        Opening = 5,
        Closing = 6,
        Opened = 7,
    };

    /// Things that have happened since the last update.
    enum class Event : u8 {
        OpenStart = 1 << 0,
        OpenEnd = 1 << 1,
        CloseStart = 1 << 2,
        CloseEnd = 1 << 3,
    };

    static const frm::State<Control> StateID_Init;

    explicit Control(eui::LayoutEx* layout);
    ~Control() override = default;

    /// Opens the control when it is updated.
    /// @return false if the control is already open or if it cannot be opened.
    virtual bool requestOpen(bool play_anim);
    virtual bool requestClose(bool play_anim);
    /// Opens the control immediately.
    /// @return false if the control is already open or if it cannot be opened.
    virtual bool open(bool play_anim);
    virtual bool close(bool play_anim);

protected:
    virtual void initEnter();
    virtual void initRun();
    virtual void initLeave();
    virtual bool initReceiveMessage(const Message& message) { return false; }

    virtual void onInitialized_() {}
    virtual void onBeforeStageGen_() {}
    virtual void onStageLoaded_() {}
    virtual void onStageUnload_() {}
    virtual void onReload_() {}
    virtual void onEvent6_() {}
    virtual void onEvent7_() {}
    virtual void onDeactivate_() {}
    virtual void onReset_() {}
    virtual void onPlayerReset_() {}
    virtual void onAfterBuildLayout_(sead::Heap* heap) {}
    virtual void onInitialize_(sead::Heap* heap) {}
    virtual void onUpdate_() {}
    virtual void onPostUpdate_() {}
    virtual void onControlOpenStart_() {}
    virtual void onControlOpenEnd_() {}
    virtual void onControlCloseStart_() {}
    virtual void onControlCloseEnd_() {}
    virtual void onOpenStart_() {}
    virtual void onOpenEnd_() {}
    virtual void onCloseStart_() {}
    virtual void onCloseEnd_() {}
    virtual void onButtonOnStart_(eui::AnimButton* button) {}
    virtual void onButtonOnEnd_(eui::AnimButton* button) {}
    virtual void onButtonOffStart_(eui::AnimButton* button) {}
    virtual void onButtonOffEnd_(eui::AnimButton* button) {}
    virtual void onButtonDownStart_(eui::AnimButton* button) {}
    virtual void onButtonDownEnd_(eui::AnimButton* button) {}
    virtual void onButtonCancelStart_(eui::AnimButton* button) {}
    virtual void onButtonCancelEnd_(eui::AnimButton* button) {}

public:
    // These are called by the screen.
    virtual void notifyInitialized() { onInitialized_(); }
    virtual void notifyBeforeStageGen() { onBeforeStageGen_(); }
    virtual void notifyStageLoaded() { onStageLoaded_(); }
    virtual void notifyStageUnload() { onStageUnload_(); }
    virtual void notifyReload() { onReload_(); }
    virtual void notifyEvent6() { onEvent6_(); }
    virtual void notifyEvent7() { onEvent7_(); }
    virtual void notifyDeactivate() { onDeactivate_(); }
    virtual void notifyReset() { onReset_(); }
    virtual void notifyPlayerReset() { onPlayerReset_(); }
    virtual void afterBuildLayout(sead::Heap* heap) { onAfterBuildLayout_(heap); }
    virtual void initialize(sead::Heap* heap);
    virtual void update();
    virtual void postUpdate() { onPostUpdate_(); }
    virtual void notifyOpenStart() { onOpenStart_(); }
    virtual void notifyOpenEnd() { onOpenEnd_(); }
    virtual void notifyCloseStart() { onCloseStart_(); }
    virtual void notifyCloseEnd() { onCloseEnd_(); }
    virtual void notifyButtonOnStart(eui::AnimButton* button) { onButtonOnStart_(button); }
    virtual void notifyButtonOnEnd(eui::AnimButton* button) { onButtonOnEnd_(button); }
    virtual void notifyButtonOffStart(eui::AnimButton* button) { onButtonOffStart_(button); }
    virtual void notifyButtonOffEnd(eui::AnimButton* button) { onButtonOffEnd_(button); }
    virtual void notifyButtonDownStart(eui::AnimButton* button) { onButtonDownStart_(button); }
    virtual void notifyButtonDownEnd(eui::AnimButton* button) { onButtonDownEnd_(button); }
    virtual void notifyButtonCancelStart(eui::AnimButton* button) { onButtonCancelStart_(button); }
    virtual void notifyButtonCancelEnd(eui::AnimButton* button) { onButtonCancelEnd_(button); }

protected:
    virtual void handleControlOpenStart_() { onControlOpenStart_(); }
    virtual void handleControlOpenEnd_() { onControlOpenEnd_(); }
    virtual void handleControlCloseStart_() { onControlCloseStart_(); }
    virtual void handleControlCloseEnd_() { onControlCloseEnd_(); }
    virtual void openStart_(bool skip_anim);
    virtual bool isOpenEnd_() const;
    virtual void openEnd_();
    virtual void skipOpen_();
    virtual void closeStart_(bool skip_anim);
    virtual bool isCloseEnd_() const;
    virtual void closeEnd_();
    virtual void skipClose_();

    /// @return the number of controls that were created for a control definition of the screen.
    s32 getControlNum_(s32 def_idx) const;
    eui::AnimButton* findButtonByTag_(s32 tag) const;
    bool isHold_(u32 mask) const;
    bool isTrig_(u32 mask) const;
    f32 getAnimationStep_() const;

    bool isOpenOrOpening_() const {
        return mState == State::OpenRequested || mState == State::SkipOpenRequested ||
               mState == State::Opening;
    }
    bool isCloseOrClosing_() const {
        return mState == State::CloseRequested || mState == State::SkipCloseRequested ||
               mState == State::Closing;
    }

public:
    /* 0x028 */ nn::util::IntrusiveListNode mScreenLink;

protected:
    /* 0x038 */ frm::StateMachineMessageTransceiver<Control> mStateMachine;
    /* 0x100 */ sead::BitFlag8 mEvents = 0;
    /* 0x104 */ State mState = State::Closed;
    /* 0x108 */ bool mIsUpdateEnabled = true;
    /// Whether the control is updated while it is closed.
    /* 0x109 */ bool mIsUpdatedWhileClosed = false;
    /* 0x110 */ eui::Animator* mOpenAnimator = nullptr;
    /* 0x118 */ eui::Animator* mCloseAnimator = nullptr;
    /* 0x120 */ ScreenBaseEx* mScreen = nullptr;
};
static_assert(sizeof(Control) == 0x128);

using ControlList = nn::util::IntrusiveList<
    Control, nn::util::IntrusiveListMemberNodeTraits<Control, &Control::mScreenLink>>;

}  // namespace ksys::ui
