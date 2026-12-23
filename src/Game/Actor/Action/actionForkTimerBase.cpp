#include "Game/Actor/Action/actionForkTimerBase.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

ForkTimerBase::ForkTimerBase(const InitArg& arg) : Fork(arg) {}

ForkTimerBase::~ForkTimerBase() = default;

bool ForkTimerBase::init_(sead::Heap* heap) {
    return Fork::init_(heap);
}

void ForkTimerBase::enter_(ksys::act::ai::InlineParamPack* params) {
    Fork::enter_(params);

    const int timer = getInitialTimer();
    if (timer > 0) {
        mTimer = timer;
    } else {
        mTimer = 0.0f;
        setEndState();
    }
}

void ForkTimerBase::leave_() {
    Fork::leave_();
}

void ForkTimerBase::loadParams_() {
    Fork::loadParams_();
}

int ForkTimerBase::getInitialTimer() {
    return 0;
}

void ForkTimerBase::calc_() {
    Fork::calc_();

    if (mTimer > 0.0f) {
        ksys::Timer::update(&mTimer, -getTimerRate());
        if (mTimer <= 0.0f)
            setEndState();
    }
}

}  // namespace uking::action
