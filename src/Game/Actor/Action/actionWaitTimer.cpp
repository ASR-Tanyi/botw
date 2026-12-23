#include "Game/Actor/Action/actionWaitTimer.h"

namespace uking::action {

WaitTimer::WaitTimer(const InitArg& arg) : ksys::act::ai::Action(arg) {}

WaitTimer::~WaitTimer() = default;

bool WaitTimer::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void WaitTimer::enter_(ksys::act::ai::InlineParamPack* params) {
    mTimer = *mWaitFrame_s;
    mFlags.set(Flag::Changeable);
}

void WaitTimer::leave_() {
    ksys::act::ai::Action::leave_();
}

void WaitTimer::loadParams_() {
    getStaticParam(&mWaitFrame_s, "WaitFrame");
}

void WaitTimer::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
