#include "Game/Actor/Action/actionForkBoneControlFrontGround.h"
#include "Game/Actor/AI/aiActorUtil.h"

namespace uking::action {

ForkBoneControlFrontGround::ForkBoneControlFrontGround(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

ForkBoneControlFrontGround::~ForkBoneControlFrontGround() = default;

bool ForkBoneControlFrontGround::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkBoneControlFrontGround::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
}

void ForkBoneControlFrontGround::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkBoneControlFrontGround::loadParams_() {
    getStaticParam(&mTargetOffset_s, "TargetOffset");
}

void ForkBoneControlFrontGround::calc_() {
    if (!ai::checkASHoldEventActive(mActor, 0x2c, nullptr, 0, 0))
        return;
    sead::Vector3f pos;
    getGroundPosBelowTargetOffset(&pos, 1.0f);
    ai::setBoneControlLookAtPos(mActor, pos);
}

}  // namespace uking::action
