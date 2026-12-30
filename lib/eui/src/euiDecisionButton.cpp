#include "eui/euiDecisionButton.h"

namespace eui {

const char* DecisionButton::getClassName() const {
    return "DecisionButton";
}

DecisionButton::DecisionButton(const DecisionButton& other, LayoutEx* layout, sead::Heap* heap) {
    CloneImpl_(other, layout, heap);
    mFlags.set(Flag_ExcludesDown);
}

bool DecisionButton::ProcessOn() {
    switch (mState) {
    case State_OffIdle:
        StartOn();
        ChangeState(State_On);
        return true;
    case State_Off:
        StartOn();
        ChangeState(State_On);
        return true;
    case State_On:
    case State_OnIdle:
    case State_Down:
    case State_DownIdle:
        return true;
    case State_Cancel:
        return false;
    }
    return true;
}

bool DecisionButton::ProcessOff() {
    switch (mState) {
    case State_On:
        StartOff();
        ChangeState(State_Off);
        return true;
    case State_OnIdle:
        StartOff();
        ChangeState(State_Off);
        return true;
    default:
        return true;
    }
}

void DecisionButton::FinishDown() {
    ChangeState(State_DownIdle);
}

}  // namespace eui
