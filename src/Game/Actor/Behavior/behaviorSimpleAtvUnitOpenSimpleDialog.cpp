#include "Game/Actor/Behavior/behaviorSimpleAtvUnitOpenSimpleDialog.h"
#include "KingSystem/System/Timer.h"

namespace uking::behavior {

// FIXME: implement
bool SimpleAtvUnitOpenSimpleDialog::updateForPreDelete() {
    return true;
}

SimpleAtvUnitOpenSimpleDialog::SimpleAtvUnitOpenSimpleDialog(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

SimpleAtvUnitOpenSimpleDialog::~SimpleAtvUnitOpenSimpleDialog() = default;

// FIXME: implement
bool SimpleAtvUnitOpenSimpleDialog::init_(sead::Heap* heap) {
    return true;
}

void SimpleAtvUnitOpenSimpleDialog::enter() {
    if (!_85)
        startDialogTimer();
}

void SimpleAtvUnitOpenSimpleDialog::calc() {
    if (shouldSuppressDialog() || _85 || _84)
        return;

    if (mTimer > 0.0f)
        ksys::Timer::update(&mTimer, -1.0f);
    else
        openDialog();
}

// FIXME: implement
void SimpleAtvUnitOpenSimpleDialog::openDialog() {}

void SimpleAtvUnitOpenSimpleDialog::leave() {}

void SimpleAtvUnitOpenSimpleDialog::loadParams() {
    getStaticParam(&mCloseOption_s, "CloseOption");
    getStaticParam(&mTimer_s, "Timer");
    getStaticParam(&mDelayTimer_s, "DelayTimer");
    getStaticParam(&mType_s, "Type");
    getStaticParam(&mOnce_s, "Once");
    getStaticParam(&mMstxtName_s, "mstxtName");
    getStaticParam(&mLabelName_s, "labelName");
    getAITreeVariable(&mSimpleDialogUnit_a, "SimpleDialogUnit");
}

void SimpleAtvUnitOpenSimpleDialog::startDialogTimer() {
    _84 = false;
    f32 timer = 0.0f;
    if (*mDelayTimer_s > 0)
        timer = *mDelayTimer_s;
    else if (!shouldSuppressDialog())
        openDialog();
    mTimer = timer;
}

}  // namespace uking::behavior
