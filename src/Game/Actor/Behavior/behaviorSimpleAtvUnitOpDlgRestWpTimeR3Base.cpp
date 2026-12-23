#include "Game/Actor/Behavior/behaviorSimpleAtvUnitOpDlgRestWpTimeR3Base.h"

namespace uking::behavior {

SimpleAtvUnitOpDlgRestWpTimeR3Base::SimpleAtvUnitOpDlgRestWpTimeR3Base(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

SimpleAtvUnitOpDlgRestWpTimeR3Base::~SimpleAtvUnitOpDlgRestWpTimeR3Base() = default;

// FIXME: implement
bool SimpleAtvUnitOpDlgRestWpTimeR3Base::init_(sead::Heap* heap) {
    return true;
}

void SimpleAtvUnitOpDlgRestWpTimeR3Base::enter() {}

// FIXME: implement
void SimpleAtvUnitOpDlgRestWpTimeR3Base::calc() {}

void SimpleAtvUnitOpDlgRestWpTimeR3Base::leave() {}

void SimpleAtvUnitOpDlgRestWpTimeR3Base::loadParams() {
    getStaticParam(&mCloseOption_s, "CloseOption");
    getStaticParam(&mTimer_s, "Timer");
    getStaticParam(&mType_s, "Type");
    getStaticParam(&mRestTime_s, "RestTime");
    getStaticParam(&mMstxtName_s, "mstxtName");
    getStaticParam(&mLabelName_s, "labelName");
    getAITreeVariable(&mInBeastGanonVoiceSequence_a, "InBeastGanonVoiceSequence");
    getAITreeVariable(&mIsWeakPointAppearMode_a, "IsWeakPointAppearMode");
    getAITreeVariable(&mWeakPointCounter_a, "WeakPointCounter");
    getAITreeVariable(&mSimpleDialogUnit_a, "SimpleDialogUnit");
}

}  // namespace uking::behavior
