#include "Game/Actor/AI/aiTargetPosDynParamRotFromMyPos.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

TargetPosDynParamRotFromMyPos::TargetPosDynParamRotFromMyPos(const InitArg& arg)
    : TargetActorPos(arg) {}

TargetPosDynParamRotFromMyPos::~TargetPosDynParamRotFromMyPos() = default;

bool TargetPosDynParamRotFromMyPos::init_(sead::Heap* heap) {
    return TargetActorPos::init_(heap);
}

void TargetPosDynParamRotFromMyPos::enter_(ksys::act::ai::InlineParamPack* params) {
    TargetActorPos::enter_(params);
}

void TargetPosDynParamRotFromMyPos::calc_() {
    TargetActorPos::calc_();
}

void TargetPosDynParamRotFromMyPos::leave_() {
    TargetActorPos::leave_();
}

void TargetPosDynParamRotFromMyPos::getBasePos(sead::Vector3f* pos) const {
    mActor->getMtx().getTranslation(*pos);
}

// NON_MATCHING: regalloc
void TargetPosDynParamRotFromMyPos::getTargetPos(sead::Vector3f* pos) {
    const sead::Vector3f target_pos = *mTargetPos_d;
    sead::Vector3f base_pos;
    getBasePos(&base_pos);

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

    const sead::Vector3f angle = *mAngle_d;
    sead::Matrix33f mtx;
    mtx.makeR(angle);
    diff.mul(mtx);
    *pos = base_pos + diff;
}

void TargetPosDynParamRotFromMyPos::loadParams_() {
    TargetActorPos::loadParams_();
    getStaticParam(&mMinDist_s, "MinDist");
    getDynamicParam(&mAngle_d, "Angle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
