#include "Game/Actor/Behavior/behaviorSimpleAtvUnitOpenSimpleDialog.h"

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

// FIXME: implement
void SimpleAtvUnitOpenSimpleDialog::enter() {}

// FIXME: implement
void SimpleAtvUnitOpenSimpleDialog::calc() {}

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

// FIXME: implement
void SimpleAtvUnitOpenSimpleDialog::startDialogTimer() {}

}  // namespace uking::behavior
