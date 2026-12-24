#include "Game/Actor/Action/actionBackStepToTargetPos.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

BackStepToTargetPos::BackStepToTargetPos(const InitArg& arg) : BackStepToTarget(arg) {}

BackStepToTargetPos::~BackStepToTargetPos() = default;

bool BackStepToTargetPos::init_(sead::Heap* heap) {
    return BackStepToTarget::init_(heap);
}

void BackStepToTargetPos::enter_(ksys::act::ai::InlineParamPack* params) {
    mActor->getMtx().getTranslation(mStartPos);
    BackStepToTarget::enter_(params);
}

void BackStepToTargetPos::leave_() {
    BackStepToTarget::leave_();
}

void BackStepToTargetPos::loadParams_() {
    BackStepToTarget::loadParams_();
    getStaticParam(&mIsJumpHeightFromHigherPos_s, "IsJumpHeightFromHigherPos");
    getStaticParam(&mStartAS_s, "StartAS");
    getStaticParam(&mLoopAS_s, "LoopAS");
    getStaticParam(&mPreLandAS_s, "PreLandAS");
    getStaticParam(&mEndAS_s, "EndAS");
}

void BackStepToTargetPos::calc_() {
    BackStepToTarget::calc_();
}

void BackStepToTargetPos::playStartAS() {
    playAS(mStartAS_s.cstr(), false, 0, 0, -1.0f);
}

void BackStepToTargetPos::playLoopAS() {
    playAS(mLoopAS_s.cstr(), false, 0, 0, -1.0f);
}

void BackStepToTargetPos::playPreLandAS() {
    playAS(mPreLandAS_s.cstr(), true, 0, 0, -1.0f);
}

void BackStepToTargetPos::playEndAS() {
    playAS(mEndAS_s.cstr(), true, 0, 0, -1.0f);
}

void BackStepToTargetPos::calcJumpVelocity(f32* speed, sead::Vector3f* dir) const {
    f32 time = 0;
    const f32 gravity = *mJumpGravity_s / (30.0f * 30.0f);
    sead::Vector3f velocity;
    ai::calcJumpVelocityToPos(&velocity, mActor, *mTargetPos_d, &time, getJumpHeight(), gravity);
    *speed = velocity.normalize();
    *dir = velocity;
}

void BackStepToTargetPos::getDirToTarget(sead::Vector3f* dir, const sead::Vector3f& normal) const {
    ksys::util::projectOnPlane(dir, mStartPos - *mTargetPos_d, normal);
    dir->normalize();
}

// NON_MATCHING: a branch goes to a different return
f32 BackStepToTargetPos::getJumpHeight() const {
    if (!*mIsJumpHeightFromHigherPos_s)
        return *mJumpHeight_s;
    if (mStartPos.y >= mTargetPos_d->y)
        return *mJumpHeight_s;
    return mTargetPos_d->y + *mJumpHeight_s - mStartPos.y;
}

}  // namespace uking::action
