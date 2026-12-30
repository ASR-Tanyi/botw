#include "KingSystem/Framework/frmStateMachine.h"

namespace ksys::frm {

const StateBase StateBase::Invalid{-1};

s32 StateBase::sNumStates;

StateMachineImpl::StateMachineImpl(IStateFactory* factory, const StateBase& initial_state)
    : mFactory(factory) {
    if (initial_state.isValid())
        mNextState = &initial_state;
}

// NON_MATCHING: csel with swapped operands
const StateBase& StateMachineImpl::getState() const {
    return mCurrentState ? *mCurrentState->getState() :
           mNextState    ? *mNextState :
                           StateBase::Invalid;
}

void StateMachineImpl::run() {
    mFactory->destroy(&mPrevState);
    if (mCurrentState)
        mCurrentState->run();
}

void StateMachineImpl::leaveState() {
    if (!mCurrentState)
        return;
    mPrevStateId = mCurrentState->getState();
    mCurrentState->leave();
    mPrevState = mCurrentState;
    mCurrentState = nullptr;
}

void StateMachineImpl::changeState(const StateBase& state) {
    mNextState = &state;
    leaveState();
    enterNextState();
}

}  // namespace ksys::frm
