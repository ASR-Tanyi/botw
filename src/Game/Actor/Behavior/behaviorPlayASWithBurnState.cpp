#include "Game/Actor/Behavior/behaviorPlayASWithBurnState.h"

namespace uking::behavior {

PlayASWithBurnState::PlayASWithBurnState(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

PlayASWithBurnState::~PlayASWithBurnState() = default;

bool PlayASWithBurnState::init_(sead::Heap* heap) {
    return true;
}

void PlayASWithBurnState::enter() {
    setASForBurnState(calcNextState());
}

// FIXME: implement
void PlayASWithBurnState::setASForBurnState(s32 state) {}

// FIXME: implement
s32 PlayASWithBurnState::calcNextState() {
    return 0;
}

void PlayASWithBurnState::calc() {
    setASForBurnState(calcNextState());
}

void PlayASWithBurnState::leave() {}

void PlayASWithBurnState::loadParams() {
    getStaticParam(&mTargetIdx_s, "TargetIdx");
    getStaticParam(&mSeqBankIdx_s, "SeqBankIdx");
    getStaticParam(&mOnWaitASName_s, "OnWaitASName");
    getStaticParam(&mOnToOffASName_s, "OnToOffASName");
    getStaticParam(&mOffToOnASName_s, "OffToOnASName");
}

}  // namespace uking::behavior
