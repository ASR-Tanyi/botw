#include "Game/Actor/Behavior/behaviorSimpleAtvUnitOpDlgRestWpTimeR3.h"

namespace uking::behavior {

SimpleAtvUnitOpDlgRestWpTimeR3::SimpleAtvUnitOpDlgRestWpTimeR3(const InitArg& arg)
    : SimpleAtvUnitOpDlgRestWpTimeR3Base(arg) {}

SimpleAtvUnitOpDlgRestWpTimeR3::~SimpleAtvUnitOpDlgRestWpTimeR3() = default;

bool SimpleAtvUnitOpDlgRestWpTimeR3::init_(sead::Heap* heap) {
    return SimpleAtvUnitOpDlgRestWpTimeR3Base::init_(heap);
}

void SimpleAtvUnitOpDlgRestWpTimeR3::enter() {
    SimpleAtvUnitOpDlgRestWpTimeR3Base::enter();
}

void SimpleAtvUnitOpDlgRestWpTimeR3::calc() {
    SimpleAtvUnitOpDlgRestWpTimeR3Base::calc();
}

void SimpleAtvUnitOpDlgRestWpTimeR3::leave() {
    SimpleAtvUnitOpDlgRestWpTimeR3Base::leave();
}

// FIXME: implement
void SimpleAtvUnitOpDlgRestWpTimeR3::selectMessageVariant() {}

void SimpleAtvUnitOpDlgRestWpTimeR3::loadParams() {
    SimpleAtvUnitOpDlgRestWpTimeR3Base::loadParams();
    getStaticParam(&mLabelName3_s, "labelName3");
    getStaticParam(&mLabelName2_s, "labelName2");
}

}  // namespace uking::behavior
