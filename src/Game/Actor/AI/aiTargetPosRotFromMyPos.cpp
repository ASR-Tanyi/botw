#include "Game/Actor/AI/aiTargetPosRotFromMyPos.h"
#include <random/seadGlobalRandom.h>
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

TargetPosRotFromMyPos::TargetPosRotFromMyPos(const InitArg& arg) : TargetActorPos(arg) {}

TargetPosRotFromMyPos::~TargetPosRotFromMyPos() = default;

bool TargetPosRotFromMyPos::init_(sead::Heap* heap) {
    return TargetActorPos::init_(heap);
}

void TargetPosRotFromMyPos::enter_(ksys::act::ai::InlineParamPack* params) {
    sead::Vector3f rot;
    if (*mIsRandSign_s) {
        const f32 sign = sead::GlobalRandom::instance()->getU32() & 2 ? 1 : -1;
        rot = sign * *mAngle_s;
    } else {
        rot = *mAngle_s;
    }
    mRot = rot;
    TargetActorPos::enter_(params);
}

void TargetPosRotFromMyPos::calc_() {
    TargetActorPos::calc_();
}

void TargetPosRotFromMyPos::leave_() {
    TargetActorPos::leave_();
}

// NON_MATCHING: regalloc
void TargetPosRotFromMyPos::getTargetPos(sead::Vector3f* pos) {
    const sead::Vector3f target_pos = *mTargetPos_d;
    const sead::Vector3f base_pos = mActor->getMtx().getTranslation();

    sead::Vector3f diff = target_pos - base_pos;
    const f32 dist = sead::Vector2f(diff.x, diff.z).length();
    const f32 min_dist = *mMinDist_s;
    if (dist < min_dist) {
        const f32 length = sead::Vector3f(diff.x, 0.0f, diff.z).length();
        if (length > 0.0f) {
            diff.x *= min_dist / length;
            diff.z *= min_dist / length;
        }
    }

    sead::Matrix33f mtx;
    mtx.makeR(mRot);
    diff.mul(mtx);
    *pos = base_pos + diff;
}

void TargetPosRotFromMyPos::loadParams_() {
    TargetActorPos::loadParams_();
    getStaticParam(&mIsRandSign_s, "IsRandSign");
    getStaticParam(&mAngle_s, "Angle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mMinDist_s, "MinDist");
}

}  // namespace uking::ai
