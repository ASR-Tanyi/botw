#include "eui/euiButtonBase.h"
#include "eui/euiButtonGroup.h"
#include "eui/euiLayoutEx.h"
#include "eui/euiScreen.h"

namespace eui {

const char* ButtonBase::getClassName() const {
    return "ButtonBase";
}

ButtonBase::ButtonBase() = default;

inline void ButtonBase::RequestUpdate() {
    if (!mUpdateLink.IsLinked())
        mLayout->getScreen()->getButtonGroup()->GetUpdateList().push_front(*this);
}

inline void ButtonBase::PushAction(Action action) {
    for (s32 i = 0; i < mNumActions; ++i) {
        if (mActions(i) == action) {
            mNumActions = i + 1;
            return;
        }
    }
    if (mNumActions < 4) {
        mActions(mNumActions) = action;
        ++mNumActions;
    }
}

void ButtonBase::On() {
    if (!mFlags.isOnAll(Flag_AcceptsOn | Flag_Active))
        return;
    PushAction(Action_On);
    RequestUpdate();
}

void ButtonBase::Off() {
    if (!mFlags.isOnAll(Flag_AcceptsOff))
        return;
    PushAction(Action_Off);
    RequestUpdate();
}

void ButtonBase::Down() {
    if (!mFlags.isOnAll(Flag_AcceptsDown | Flag_Active))
        return;
    PushAction(Action_Down);
    RequestUpdate();
}

void ButtonBase::Cancel() {
    if (!mFlags.isOnAll(Flag_AcceptsCancel))
        return;
    PushAction(Action_Cancel);
    RequestUpdate();
}

void ButtonBase::ForceOff() {
    mNumActions = 0;
    ForceChangeState(State_OffIdle);
}

void ButtonBase::ForceOn() {
    mNumActions = 0;
    ForceChangeState(State_OnIdle);
}

void ButtonBase::ForceDown() {
    mNumActions = 0;
    ForceChangeState(State_DownIdle);
}

inline void ButtonBase::PopAction() {
    if (mNumActions <= 0)
        return;
    for (s32 i = 0; i < mNumActions - 1; ++i)
        mActions(i) = mActions(i + 1);
    --mNumActions;
}

inline bool ButtonBase::ProcessAction() {
    switch (mActions(0)) {
    case Action_On:
        return ProcessOn();
    case Action_Off:
        return ProcessOff();
    case Action_Down:
        return ProcessDown();
    case Action_Cancel:
        return ProcessCancel();
    }
    return false;
}

inline void ButtonBase::ProcessNextAction() {
    if (mNumActions != 0 && ProcessAction())
        PopAction();
}

void ButtonBase::Update(f32 step) {
    ProcessNextAction();

    switch (mState) {
    case State_On:
        if (UpdateOn()) {
            FinishOn();
            ProcessNextAction();
        }
        break;
    case State_Off:
        if (UpdateOff()) {
            FinishOff();
            ProcessNextAction();
        }
        break;
    case State_Down:
        if (UpdateDown()) {
            FinishDown();
            ProcessNextAction();
        }
        break;
    case State_Cancel:
        if (UpdateCancel()) {
            FinishCancel();
            ProcessNextAction();
        }
        break;
    default:
        break;
    }
}

void ButtonBase::SetActive(bool active) {
    mFlags.change(Flag_Active, active);
}

bool ButtonBase::ProcessOn() {
    switch (mState) {
    case State_OffIdle:
    case State_Off:
        StartOn();
        ChangeState(State_On);
        return true;
    case State_On:
    case State_OnIdle:
    case State_DownIdle:
        return true;
    case State_Down:
    case State_Cancel:
        return false;
    }
    return true;
}

bool ButtonBase::ProcessOff() {
    switch (mState) {
    case State_On:
    case State_OnIdle:
    case State_DownIdle:
        StartOff();
        ChangeState(State_Off);
        return true;
    case State_OffIdle:
    case State_Off:
    case State_Cancel:
        return true;
    case State_Down:
        return false;
    }
    return true;
}

bool ButtonBase::ProcessDown() {
    switch (mState) {
    case State_OffIdle:
    case State_Off:
        StartOn();
        ChangeState(State_On);
        return false;
    case State_OnIdle:
        StartDown();
        ChangeState(State_Down);
        return true;
    case State_On:
    case State_Cancel:
        return false;
    case State_Down:
    case State_DownIdle:
        return true;
    }
    return true;
}

bool ButtonBase::ProcessCancel() {
    switch (mState) {
    case State_OffIdle:
    case State_On:
    case State_Off:
    case State_OnIdle:
        return true;
    case State_Down:
        return false;
    case State_DownIdle:
        StartCancel();
        ChangeState(State_Cancel);
        return true;
    case State_Cancel:
        return true;
    }
    return true;
}

bool ButtonBase::UpdateOn() {
    return true;
}

bool ButtonBase::UpdateOff() {
    return true;
}

bool ButtonBase::UpdateDown() {
    return true;
}

bool ButtonBase::UpdateCancel() {
    return true;
}

void ButtonBase::StartOn() {}

void ButtonBase::StartOff() {}

void ButtonBase::StartDown() {}

void ButtonBase::StartCancel() {}

void ButtonBase::FinishOn() {
    ChangeState(State_OnIdle);
}

void ButtonBase::FinishOff() {
    ChangeState(State_OffIdle);
}

void ButtonBase::FinishDown() {
    ChangeState(State_DownIdle);
}

void ButtonBase::FinishCancel() {
    ChangeState(State_OffIdle);
}

void ButtonBase::ChangeState(State state) {
    mState = state;
}

void ButtonBase::ForceChangeState(State state) {
    mState = state;
}

bool ButtonBase::IsDowning() const {
    if (mState == State_Down || mState == State_DownIdle)
        return true;
    for (s32 i = 0; i < mNumActions; ++i) {
        if (mActions(i) == Action_Down)
            return true;
    }
    return false;
}

}  // namespace eui
