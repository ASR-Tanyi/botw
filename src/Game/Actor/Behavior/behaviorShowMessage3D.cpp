#include "Game/Actor/Behavior/behaviorShowMessage3D.h"

namespace uking::behavior {

ShowMessage3D::ShowMessage3D(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

ShowMessage3D::~ShowMessage3D() = default;

void ShowMessage3D::enter() {
    mText.init(mActor, *mUseVoiceFolder_s);
    mText._c8 = *mIsCloseOtherMessage_s;

    sead::FixedSafeString<64> label;
    buildMessageLabel(&label);
    mText.set(label, *mDelayFrame_s);
}

void ShowMessage3D::calc() {
    mText.calc();
}

void ShowMessage3D::buildMessageLabel(sead::BufferedSafeString* label) {
    if (label)
        label->copy(mLabelName_s);
}

void ShowMessage3D::loadParams() {
    getStaticParam(&mDelayFrame_s, "DelayFrame");
    getStaticParam(&mIsCloseOtherMessage_s, "IsCloseOtherMessage");
    getStaticParam(&mUseVoiceFolder_s, "UseVoiceFolder");
    getStaticParam(&mLabelName_s, "LabelName");
}

}  // namespace uking::behavior
