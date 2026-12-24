#include "Game/Actor/AI/aiViewWaitWithFaceView.h"
#include "Game/Actor/AI/aiActorUtil.h"

namespace uking::ai {

ViewWaitWithFaceView::ViewWaitWithFaceView(const InitArg& arg) : ViewWait(arg) {}

ViewWaitWithFaceView::~ViewWaitWithFaceView() = default;

bool ViewWaitWithFaceView::init_(sead::Heap* heap) {
    return ViewWait::init_(heap);
}

void ViewWaitWithFaceView::enter_(ksys::act::ai::InlineParamPack* params) {
    ViewWait::enter_(params);
}

void ViewWaitWithFaceView::leave_() {
    clearBoneControlLookAt(mActor);
}

void ViewWaitWithFaceView::calc_() {
    if (*mUseSimpleOffset_s)
        setBoneControlLookAtPosWithOffset(mActor, getTargetPos());
    else
        setBoneControlLookAtPos(mActor, getTargetPos());
    ViewWait::calc_();
}

void ViewWaitWithFaceView::loadParams_() {
    ViewWait::loadParams_();
    getStaticParam(&mUseSimpleOffset_s, "UseSimpleOffset");
}

}  // namespace uking::ai
