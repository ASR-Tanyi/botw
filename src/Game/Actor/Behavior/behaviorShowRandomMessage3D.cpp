#include "Game/Actor/Behavior/behaviorShowRandomMessage3D.h"
#include <random/seadGlobalRandom.h>

namespace uking::behavior {

ShowRandomMessage3D::ShowRandomMessage3D(const InitArg& arg) : ShowMessage3D(arg) {}

ShowRandomMessage3D::~ShowRandomMessage3D() = default;

void ShowRandomMessage3D::calc() {
    ShowMessage3D::calc();
}

void ShowRandomMessage3D::loadParams() {
    ShowMessage3D::loadParams();
    getStaticParam(&mRandomWidth_s, "RandomWidth");
}

void ShowRandomMessage3D::buildMessageLabel(sead::BufferedSafeString* label) {
    if (!label)
        return;

    label->clear();
    const s32 width = *mRandomWidth_s;
    const u32 idx = sead::GlobalRandom::instance()->getU32(width);
    label->format("%s_%02d", mLabelName_s.cstr(), idx);
}

}  // namespace uking::behavior
