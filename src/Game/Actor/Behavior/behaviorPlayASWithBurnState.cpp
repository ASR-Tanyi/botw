#include "Game/Actor/Behavior/behaviorPlayASWithBurnState.h"

namespace uking::behavior {

PlayASWithBurnState::PlayASWithBurnState(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

PlayASWithBurnState::~PlayASWithBurnState() = default;

bool PlayASWithBurnState::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void PlayASWithBurnState::enter() {}

// FIXME: implement
void PlayASWithBurnState::setASForBurnState() {}

// FIXME: implement
void PlayASWithBurnState::calcNextState() {}

// FIXME: implement
void PlayASWithBurnState::calc() {}

void PlayASWithBurnState::leave() {}

void PlayASWithBurnState::loadParams() {
    getStaticParam(&mTargetIdx_s, "TargetIdx");
    getStaticParam(&mSeqBankIdx_s, "SeqBankIdx");
    getStaticParam(&mOnWaitASName_s, "OnWaitASName");
    getStaticParam(&mOnToOffASName_s, "OnToOffASName");
    getStaticParam(&mOffToOnASName_s, "OffToOnASName");
}

}  // namespace uking::behavior
