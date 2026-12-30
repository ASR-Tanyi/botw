#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <prim/seadBitFlag.h>
#include "eui/euiControlBase.h"

namespace eui {

/// The state machine of a button.
class ButtonBase : public ControlBase {
public:
    enum State {
        State_OffIdle = 0,
        State_On = 1,
        State_Off = 2,
        State_OnIdle = 3,
        State_Down = 4,
        State_DownIdle = 5,
        State_Cancel = 6,
    };

    enum Action : u8 {
        Action_On = 0,
        Action_Off = 1,
        Action_Down = 2,
        Action_Cancel = 3,
    };

    enum Flag : u16 {
        Flag_AcceptsOn = 1 << 0,
        Flag_AcceptsOff = 1 << 1,
        Flag_AcceptsDown = 1 << 2,
        Flag_AcceptsCancel = 1 << 3,
        Flag_Active = 1 << 4,
        /// Other exclusive buttons cannot be pressed while this button is being pressed.
        Flag_ExcludesDown = 1 << 5,
        Flag_Touch = 1 << 6,
        Flag_RepeatOn = 1 << 7,
        Flag_NoTrigTouchOn = 1 << 8,
        Flag_DownWithTouchOn = 1 << 9,
        Flag_Draggable = 1 << 10,
        /// Flag_Touch has to be set once the button is off or on again.
        Flag_TouchRequested = 1 << 11,
        Flag_SelectedByBoxCursor = 1 << 12,
        /// The button is the main button of a parts layout.
        Flag_IsPartsButton = 1 << 13,
        Flag_Repeated = 1 << 14,
    };

    const char* getClassName() const override;
    NN_RUNTIME_TYPEINFO(ControlBase)

    ButtonBase();
    ~ButtonBase() override = default;

    void Update(f32 step) override;

    virtual void On();
    virtual void Off();
    virtual void Down();
    virtual void Cancel();
    virtual void ForceOff();
    virtual void ForceOn();
    virtual void ForceDown();
    virtual void SetActive(bool active);

protected:
    // These functions return whether the action has been processed.
    virtual bool ProcessOn();
    virtual bool ProcessOff();
    virtual bool ProcessDown();
    virtual bool ProcessCancel();

    // These functions return whether the state is finished.
    virtual bool UpdateOn();
    virtual bool UpdateOff();
    virtual bool UpdateDown();
    virtual bool UpdateCancel();

    virtual void StartOn();
    virtual void StartOff();
    virtual void StartDown();
    virtual void StartCancel();

    virtual void FinishOn();
    virtual void FinishOff();
    virtual void FinishDown();
    virtual void FinishCancel();

    virtual void ChangeState(State state);
    virtual void ForceChangeState(State state);

public:
    /// @return whether the button is being pressed or is about to be pressed.
    bool IsDowning() const;

    State GetState() const { return State(mState); }
    bool HasAction() const { return mNumActions != 0; }
    bool IsActive() const { return mFlags.isOn(Flag_Active); }
    bool IsTouch() const { return mFlags.isOn(Flag_Touch); }
    const sead::BitFlag16& GetFlags() const { return mFlags; }
    sead::BitFlag16& GetFlags() { return mFlags; }
    s32 GetTag() const { return mTag; }
    /// @return the value of the property that is used to select the sounds of the button.
    u8 GetButtonProperty() const { return mButtonProperty; }
    void SetTag(s32 tag) { mTag = tag; }
    void SetRepeated(bool on) { mFlags.change(Flag_Repeated, on); }

    /// Only linked if the button has to be updated.
    /* 0x28 */ nn::util::IntrusiveListNode mUpdateLink;

protected:
    void PushAction(Action action);
    void PopAction();
    bool ProcessAction();
    void ProcessNextAction();
    void RequestUpdate();

    /// See State.
    /* 0x38 */ u8 mState = State_OffIdle;
    /* 0x39 */ u8 mButtonProperty = 0;
    /* 0x3a */ sead::BitFlag16 mFlags{Flag_AcceptsOn | Flag_AcceptsOff | Flag_AcceptsDown |
                                      Flag_AcceptsCancel | Flag_Active};
    /* 0x3c */ sead::SafeArray<Action, 4> mActions;
    /* 0x40 */ s32 mNumActions = 0;
    /* 0x44 */ s32 mTag = 0;
};
static_assert(sizeof(ButtonBase) == 0x48);

}  // namespace eui
