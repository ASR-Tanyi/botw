#include "Game/Actor/AI/aiOffsetTargetPos.h"
#include <cmath>
#include <random/seadGlobalRandom.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

OffsetTargetPos::OffsetTargetPos(const InitArg& arg) : TargetActorPos(arg) {}

OffsetTargetPos::~OffsetTargetPos() = default;

bool OffsetTargetPos::init_(sead::Heap* heap) {
    return TargetActorPos::init_(heap);
}

void OffsetTargetPos::enter_(ksys::act::ai::InlineParamPack* params) {
    TargetActorPos::enter_(params);
}

void OffsetTargetPos::calc_() {
    TargetActorPos::calc_();
}

void OffsetTargetPos::leave_() {
    TargetActorPos::leave_();
}

// NON_MATCHING: regalloc
void OffsetTargetPos::getTargetPos(sead::Vector3f* pos) {
    sead::Vector3f diff;
    getBasePos(&diff);
    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    diff -= actor_pos;

    sead::Vector3f dir = diff;
    dir.y = 0.0f;
    const f32 distance = dir.normalize();

    sead::Vector3f side = sead::Vector3f::zero;
    if (*mSideDist_s != 0.0f) {
        side = {*mSideDist_s, 0.0f, 0.0f};
        ksys::util::rotateY(&side, std::atan2(dir.x, dir.z));
        if (*mIsRandSide_s)
            side *= sead::GlobalRandom::instance()->getU32() & 2 ? 1 : -1;
    }

    const f32 offset = sead::Mathf::max(*mMinDist_s, distance + *mOffset_s) * *mDir_s;
    pos->x = actor_pos.x + dir.x * offset + side.x;
    pos->y = actor_pos.y + diff.y + side.y;
    pos->z = actor_pos.z + dir.z * offset + side.z;
}

void OffsetTargetPos::loadParams_() {
    TargetActorPos::loadParams_();
    getStaticParam(&mDir_s, "Dir");
    getStaticParam(&mOffset_s, "Offset");
    getStaticParam(&mMinDist_s, "MinDist");
    getStaticParam(&mSideDist_s, "SideDist");
    getStaticParam(&mIsRandSide_s, "IsRandSide");
}

}  // namespace uking::ai
