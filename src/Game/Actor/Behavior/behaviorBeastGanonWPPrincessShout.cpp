#include "Game/Actor/Behavior/behaviorBeastGanonWPPrincessShout.h"

namespace uking::behavior {

BeastGanonWPPrincessShout::BeastGanonWPPrincessShout(const InitArg& arg)
    : SimpleAtvUnitOpenSimpleDialog(arg) {}

BeastGanonWPPrincessShout::~BeastGanonWPPrincessShout() = default;

bool BeastGanonWPPrincessShout::init_(sead::Heap* heap) {
    return SimpleAtvUnitOpenSimpleDialog::init_(heap);
}

void BeastGanonWPPrincessShout::enter() {
    SimpleAtvUnitOpenSimpleDialog::enter();
}

void BeastGanonWPPrincessShout::calc() {
    SimpleAtvUnitOpenSimpleDialog::calc();
}

void BeastGanonWPPrincessShout::leave() {
    SimpleAtvUnitOpenSimpleDialog::leave();
}

void BeastGanonWPPrincessShout::loadParams() {
    SimpleAtvUnitOpenSimpleDialog::loadParams();
    getStaticParam(&mSingleIdx_s, "SingleIdx");
    getStaticParam(&mLabelName2_s, "labelName2");
    getStaticParam(&mLabelName3_s, "labelName3");
    getStaticParam(&mLabelName4_s, "labelName4");
    getStaticParam(&mLabelName5_s, "labelName5");
    getStaticParam(&mLabelName6_s, "labelName6");
    getStaticParam(&mLabelName7_s, "labelName7");
    getStaticParam(&mLabelName8_s, "labelName8");
    getStaticParam(&mLabelName9_s, "labelName9");
    getStaticParam(&mLabelName10_s, "labelName10");
    getAITreeVariable(&mWeakPointActiveFlag_a, "WeakPointActiveFlag");
}

// FIXME: implement
void BeastGanonWPPrincessShout::startDialogTimer() {}

}  // namespace uking::behavior
