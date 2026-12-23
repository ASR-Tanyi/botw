#include "Game/Actor/Behavior/behaviorSimpleAtvUnitOpenDlgBase.h"

namespace uking::behavior {

SimpleAtvUnitOpenDlgBase::SimpleAtvUnitOpenDlgBase(const InitArg& arg)
    : SimpleAtvUnitOpenSimpleDialog(arg) {}

SimpleAtvUnitOpenDlgBase::~SimpleAtvUnitOpenDlgBase() = default;

bool SimpleAtvUnitOpenDlgBase::init_(sead::Heap* heap) {
    if (!SimpleAtvUnitOpenSimpleDialog::init_(heap))
        return false;

    mShownMessages = 0;
    return true;
}

void SimpleAtvUnitOpenDlgBase::enter() {
    SimpleAtvUnitOpenSimpleDialog::enter();
}

void SimpleAtvUnitOpenDlgBase::calc() {
    SimpleAtvUnitOpenSimpleDialog::calc();
}

void SimpleAtvUnitOpenDlgBase::leave() {
    SimpleAtvUnitOpenSimpleDialog::leave();
}

void SimpleAtvUnitOpenDlgBase::loadParams() {
    SimpleAtvUnitOpenSimpleDialog::loadParams();
}

// FIXME: implement
void SimpleAtvUnitOpenDlgBase::startDialogTimer() {}

}  // namespace uking::behavior
