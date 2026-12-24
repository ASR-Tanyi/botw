#include "Game/Actor/Action/actionForkMoveDistanceCheckByDistance.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ForkMoveDistanceCheckByDistance::ForkMoveDistanceCheckByDistance(const InitArg& arg) : Fork(arg) {}

ForkMoveDistanceCheckByDistance::~ForkMoveDistanceCheckByDistance() = default;

bool ForkMoveDistanceCheckByDistance::init_(sead::Heap* heap) {
    return Fork::init_(heap);
}

void ForkMoveDistanceCheckByDistance::enter_(ksys::act::ai::InlineParamPack* params) {
    Fork::enter_(params);
    mActor->getMtx().getTranslation(mStartPos);
}

void ForkMoveDistanceCheckByDistance::leave_() {
    Fork::leave_();
}

void ForkMoveDistanceCheckByDistance::loadParams_() {
    Fork::loadParams_();
    getStaticParam(&mIsCheckOnlyXZ_s, "IsCheckOnlyXZ");
}

// NON_MATCHING: branching
void ForkMoveDistanceCheckByDistance::calc_() {
    Fork::calc_();
    const sead::Vector3f pos = mActor->getMtx().getTranslation();
    sead::Vector3f diff = mStartPos - pos;
    if (*mIsCheckOnlyXZ_s)
        diff.y = 0.0f;
    if (diff.length() >= getDistanceThreshold())
        setEndState();
}

}  // namespace uking::action
