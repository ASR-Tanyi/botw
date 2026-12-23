#include "Game/Actor/Behavior/behaviorGanonBeastFirstMessage.h"

namespace uking::behavior {

GanonBeastFirstMessage::GanonBeastFirstMessage(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

GanonBeastFirstMessage::~GanonBeastFirstMessage() = default;

// FIXME: implement
bool GanonBeastFirstMessage::init_(sead::Heap* heap) {
    return true;
}

void GanonBeastFirstMessage::enter() {
    if (mState == 5) {
        _b4 = false;
        return;
    }

    ++*mGanonBeastVoiceSequenceCount_a;
    _b4 = true;
    mMessageIdx = 0;
    if (*mDelayTimer_s <= 0) {
        showNextMessage();
    } else {
        mTimer = *mDelayTimer_s;
        mState = 1;
    }
}

// FIXME: implement
void GanonBeastFirstMessage::showNextMessage() {}

// FIXME: implement
void GanonBeastFirstMessage::calc() {}

void GanonBeastFirstMessage::leave() {
    if (*mOnce_s && mState >= 2)
        mState = 5;

    if (_b4 && mState <= 4) {
        --*mGanonBeastVoiceSequenceCount_a;
        _b4 = false;
    }
}

void GanonBeastFirstMessage::loadParams() {
    getStaticParam(&mCloseOption_s, "CloseOption");
    getStaticParam(&mDelayTimer_s, "DelayTimer");
    getStaticParam(&mType_s, "Type");
    getStaticParam(&mInterval_s, "Interval");
    getStaticParam(&mOnce_s, "Once");
    getStaticParam(&mMstxtName_s, "mstxtName");
    getStaticParam(&mLabelName_s, "labelName");
    getStaticParam(&mLabelName2_s, "labelName2");
    getStaticParam(&mLabelName3_s, "labelName3");
    getAITreeVariable(&mGanonBeastVoiceSequenceCount_a, "GanonBeastVoiceSequenceCount");
    getAITreeVariable(&mSimpleDialogUnit_a, "SimpleDialogUnit");
}

}  // namespace uking::behavior
