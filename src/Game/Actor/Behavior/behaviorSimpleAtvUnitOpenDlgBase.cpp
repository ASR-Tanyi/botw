#include "Game/Actor/Behavior/behaviorSimpleAtvUnitOpenDlgBase.h"

namespace uking::behavior {

SimpleAtvUnitOpenDlgBase::SimpleAtvUnitOpenDlgBase(const InitArg& arg)
    : SimpleAtvUnitOpenSimpleDialog(arg) {}

SimpleAtvUnitOpenDlgBase::~SimpleAtvUnitOpenDlgBase() = default;

// FIXME: implement
bool SimpleAtvUnitOpenDlgBase::init_(sead::Heap* heap) {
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
