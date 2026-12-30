#pragma once

#include <container/seadBuffer.h>
#include <container/seadPtrArray.h>
#include <eui/euiButtonGroup.h>
#include <eui/euiUIController.h>
#include <prim/seadBitFlag.h>
#include "KingSystem/Framework/frmStateMachine.h"
#include "KingSystem/System/UI/Control.h"
#include "KingSystem/System/UI/ScreenBase.h"
#include "KingSystem/Utils/Thread/ActorMessageTransceiver.h"

namespace ksys::frm {
class SeadController;
}

namespace ksys::ui {

/// Describes one or several controls of a screen.
struct ControlDef {
    enum class Type {
        /// There is one control with that name.
        Single = 0,
        /// The names of the controls end with a number.
        Numbered = 1,
    };

    const char* name;
    void* _8;
    Type type;
};

using ControlDefTable = sead::Buffer<const ControlDef>;

/// A screen that contains controls.
// The names of most functions are unofficial.
class ScreenBaseEx : public ScreenBase, public ActorMessageTransceiver::IHandler {
    SEAD_RTTI_OVERRIDE(ScreenBaseEx, ScreenBase)
public:
    enum class ScreenFlag : u16 {
        Update = 1 << 0,
        UpdateContents = 1 << 1,
        UpdateButton = 1 << 2,
        UpdateControl = 1 << 3,
        UpdateAnimator = 1 << 4,
        _20 = 1 << 5,
        InputEnabled = 1 << 6,
        /// The state before the hit test was suspended.
        WasHitTestEnabled = 1 << 7,
        HitTestSuspended = 1 << 8,
    };

    /// Things that have happened since the last update.
    enum class Event : u8 {
        OpenStart = 1 << 0,
        OpenEnd = 1 << 1,
        CloseStart = 1 << 2,
        CloseEnd = 1 << 3,
    };

    static const frm::State<ScreenBaseEx> StateID_Init;

    ScreenBaseEx();
    ~ScreenBaseEx() override;

    void open(OpenOption option) override;
    void close(CloseOption option) override;
    void update() override;

    /// @param def_idx  An index into the table of control definitions.
    Control* getControl(s32 def_idx, s32 idx) const;
    s32 getControlNum(s32 def_idx) const;
    /// Releases the button that was pressed with the box cursor.
    void forceOffDecidedButton();
    void suspendHitTest();
    void resumeHitTest();
    bool isSeadController() const;
    frm::SeadController* getSeadController() const;
    bool isHold(u32 mask) const {
        if (!mScreenFlags.isOn(u16(ScreenFlag::InputEnabled)))
            return false;
        if (!getSeadController())
            return false;
        return mUIController && (mUIController->getHoldMask() & mask);
    }
    bool isTrig(u32 mask) const {
        if (!mScreenFlags.isOn(u16(ScreenFlag::InputEnabled)))
            return false;
        if (!getSeadController())
            return false;
        return mUIController && (mUIController->getTrigMask() & mask);
    }
    f32 getAnimationStep() const { return getAnimationStep_(); }

protected:
    void doAfterBuildLayout_(sead::Heap* heap) override;
    void doInitialize_(sead::Heap* heap) override;
    void doUpdate_() override;
    void doDraw_(const eui::DrawInfoEx::RenderBufferInfo* info) override;
    void doOpenStart_() override;
    void doOpenEnd_() override;
    void doCloseStart_() override;
    void doCloseEnd_() override;
    void doButtonOnStart_(eui::AnimButton* button) override;
    void doButtonOnEnd_(eui::AnimButton* button) override;
    void doButtonOffStart_(eui::AnimButton* button) override;
    void doButtonOffEnd_(eui::AnimButton* button) override;
    void doButtonDownStart_(eui::AnimButton* button) override;
    void doButtonDownEnd_(eui::AnimButton* button) override;
    void doButtonCancelStart_(eui::AnimButton* button) override;
    void doButtonCancelEnd_(eui::AnimButton* button) override;
    void updateButton_() override;
    void updateControl_() override;
    void updateAnimator_() override;

    virtual void initEnter();
    virtual void initRun();
    virtual void initLeave();
    virtual bool initReceiveMessage(const Message& message) { return false; }

public:
    /// Opens the screen without playing the animations because a demo controls them.
    virtual void openForDemo(f32 start_frame);
    virtual void updateDemoFrame(f32 frame);
    virtual void updatePartsDemoFrame(f32 frame, const sead::SafeString& parts_name);
    virtual void closeForDemo();
    virtual void setDemoAnimator(const sead::SafeString& tag_name);
    virtual void stopDemoAnimatorAtFrame(f32 frame);
    virtual void resetDemoAnimator();
    virtual void setVisible(bool visible) { mLayout->GetRootPane()->SetVisible(visible); }
    virtual bool _288() { return false; }

protected:
    virtual void onInitialized_() {}
    virtual void onBeforeStageGen_() {}
    virtual void onStageLoaded_() {}
    virtual void onStageUnload_() {}
    virtual void onReload_() {}
    virtual void onEvent6_() {}
    virtual void onEvent7_() {}
    virtual void onDeactivate_();
    virtual void onReset_() {}
    virtual void onPlayerReset_() {}
    virtual void onAfterBuildLayout_(sead::Heap* heap) {}
    virtual void onInitialize_(sead::Heap* heap) {}
    virtual void onUpdate_() {}
    virtual void onPostUpdate_() {}

public:
    virtual void openDefault() { open(OpenOption_1); }
    virtual void closeDefault() { close(CloseOption_1); }

protected:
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
    virtual void onOpenForDemo_() {}
    virtual bool receiveMessage_(const Message& message) { return false; }
    virtual void onInitializeEnd_(sead::Heap* heap) {}
    virtual void initializeMessageTransceivers_() {}
    virtual void initializePaneTouchCheckers_(sead::Heap* heap) {}
    virtual void updatePaneTouchCheckers_() {}
    virtual void registerParamPanes_() {}

public:
    // These are called by the UI manager.
    virtual void notifyInitialized();
    virtual void notifyBeforeStageGen();
    virtual void notifyStageLoaded();
    virtual void notifyStageUnload();
    virtual void notifyReload();
    virtual void notifyEvent6();
    virtual void notifyEvent7();
    virtual void notifyDeactivate();
    virtual void notifyReset();
    virtual void notifyPlayerReset();

protected:
    using AnimatorArray = sead::PtrArray<eui::Animator>;

    /// Creates the controls that are listed in a table.
    void createControls_(const ControlDefTable* defs);

private:
    void initSunLightAnimators_(eui::LayoutEx* layout);
    void updateSunLightAnimators_();
    void initTimelineAnimators_(eui::LayoutEx* layout, sead::Heap* heap);
    /// Creates the animators with the specified name of a layout and of its parts layouts.
    /// @return the number of animators.
    s32 createTimelineAnimators_(eui::LayoutEx* layout, const sead::SafeString& tag_name);
    void collectTimelineAnimators_(AnimatorArray* animators, eui::LayoutEx* layout,
                                   const sead::SafeString& tag_name);
    void callButtonOnStart_(eui::AnimButton* button);
    void callButtonOnEnd_(eui::AnimButton* button);
    void callButtonOffStart_(eui::AnimButton* button);
    void callButtonOffEnd_(eui::AnimButton* button);
    void callButtonDownStart_(eui::AnimButton* button);
    void callButtonDownEnd_(eui::AnimButton* button);
    void callButtonCancelStart_(eui::AnimButton* button);
    void callButtonCancelEnd_(eui::AnimButton* button);

protected:
    /* 0x118 */ frm::StateMachineMessageTransceiver<ScreenBaseEx> mStateMachine;
    /* 0x1e0 */ ActorMessageTransceiver mActorMessageTransceiver;
    /// All controls that are part of the layout.
    /* 0x238 */ ControlList mAllControls;
    /* 0x248 */ const ControlDefTable* mControlDefs = nullptr;
    /* 0x250 */ sead::PtrArray<Control> mControlArray;
    /// The number of controls for each control definition.
    /* 0x260 */ sead::Buffer<s32> mControlNums;
    /* 0x270 */ f32 mDemoStartFrame = -1.0;
    /* 0x278 */ AnimatorArray mTimelineAnimators;
    /* 0x288 */ eui::Animator* mDemoAnimator = nullptr;
    /// Whether notifyDeactivate has to be called once the screen is closed.
    /* 0x290 */ bool mIsDeactivateRequested = false;
    /* 0x291 */ sead::BitFlag8 mEvents = 0;
    /* 0x292 */ sead::BitFlag16 mScreenFlags = 0;
    /* 0x294 */ s8 mInitialDrawUnitId = -1;
    /* 0x295 */ bool mInitialIsTouchDevice = false;
    /* 0x298 */ sead::FixedPtrArray<eui::Animator, 10> mSunLightAnimators;
    /* 0x2f8 */ f32 mSunLightFrame = 0.0;
};
static_assert(sizeof(ScreenBaseEx) == 0x300);

}  // namespace ksys::ui
