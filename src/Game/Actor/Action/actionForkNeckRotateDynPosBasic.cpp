#include "Game/Actor/Action/actionForkNeckRotateDynPosBasic.h"
#include "Game/Actor/AI/aiActorUtil.h"

namespace uking::action {

ForkNeckRotateDynPosBasic::ForkNeckRotateDynPosBasic(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

ForkNeckRotateDynPosBasic::~ForkNeckRotateDynPosBasic() = default;

bool ForkNeckRotateDynPosBasic::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkNeckRotateDynPosBasic::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
}

void ForkNeckRotateDynPosBasic::leave_() {
    ai::clearBoneControlLookAt(mActor);
}

void ForkNeckRotateDynPosBasic::loadParams_() {
    getStaticParam(&mUseSimpleOffset_s, "UseSimpleOffset");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void ForkNeckRotateDynPosBasic::calc_() {
    if (*mUseSimpleOffset_s)
        ai::setBoneControlLookAtPosWithOffset(mActor, *mTargetPos_d);
    else
        ai::setBoneControlLookAtPos(mActor, *mTargetPos_d);
}

}  // namespace uking::action
