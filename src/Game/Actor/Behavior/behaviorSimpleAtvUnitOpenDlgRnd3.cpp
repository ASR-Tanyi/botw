#include "Game/Actor/Behavior/behaviorSimpleAtvUnitOpenDlgRnd3.h"

namespace uking::behavior {

SimpleAtvUnitOpenDlgRnd3::SimpleAtvUnitOpenDlgRnd3(const InitArg& arg)
    : SimpleAtvUnitOpenDlgBase(arg) {}

SimpleAtvUnitOpenDlgRnd3::~SimpleAtvUnitOpenDlgRnd3() = default;

bool SimpleAtvUnitOpenDlgRnd3::init_(sead::Heap* heap) {
    return SimpleAtvUnitOpenDlgBase::init_(heap);
}

void SimpleAtvUnitOpenDlgRnd3::enter() {
    SimpleAtvUnitOpenDlgBase::enter();
}

void SimpleAtvUnitOpenDlgRnd3::calc() {
    SimpleAtvUnitOpenDlgBase::calc();
}

void SimpleAtvUnitOpenDlgRnd3::leave() {
    SimpleAtvUnitOpenDlgBase::leave();
}

void SimpleAtvUnitOpenDlgRnd3::loadParams() {
    SimpleAtvUnitOpenDlgBase::loadParams();
    getStaticParam(&mLabelName2_s, "labelName2");
    getStaticParam(&mLabelName3_s, "labelName3");
}

}  // namespace uking::behavior
