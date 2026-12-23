#include "Game/Actor/Action/actionWaitForFrame.h"

namespace uking::action {

WaitForFrame::WaitForFrame(const InitArg& arg) : ksys::act::ai::Action(arg) {}

WaitForFrame::~WaitForFrame() = default;

bool WaitForFrame::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void WaitForFrame::enter_(ksys::act::ai::InlineParamPack* params) {
    mTimer = *mFrame_d;
    if (*mValidInput_s == 1)
        mInputMask = 0xff062ff;
}

void WaitForFrame::leave_() {
    ksys::act::ai::Action::leave_();
}

void WaitForFrame::loadParams_() {
    getStaticParam(&mValidInput_s, "ValidInput");
    getDynamicParam(&mFrame_d, "Frame");
}

void WaitForFrame::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
