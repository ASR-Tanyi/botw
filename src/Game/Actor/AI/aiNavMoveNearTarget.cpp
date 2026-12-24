#include "Game/Actor/AI/aiNavMoveNearTarget.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/NavMesh/physHavokAI.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

NavMoveNearTarget::NavMoveNearTarget(const InitArg& arg) : NavMoveTarget(arg) {}

NavMoveNearTarget::~NavMoveNearTarget() = default;

bool NavMoveNearTarget::init_(sead::Heap* heap) {
    return NavMoveTarget::init_(heap);
}

void NavMoveNearTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    mTargetPos = *mTargetPos_d;
    updateTargetPos(nullptr);
    NavMoveTarget::enter_(params);
}

void NavMoveNearTarget::calc_() {
    if (isCurrentChild("直進"))
        updateTargetPos(nullptr);

    if (getCurrentChild()->isFinished() && isCurrentChild("直進")) {
        setFinished();
        return;
    }

    if (getCurrentChild()->isChangeable() && (isCurrentChild("直進") || isCurrentChild("移動")) &&
        isTargetWithinReach()) {
        setFinished();
        return;
    }

    NavMoveTarget::calc_();
}

void NavMoveNearTarget::leave_() {
    NavMoveTarget::leave_();
}

void NavMoveNearTarget::loadParams_() {
    NavMoveTarget::loadParams_();
    getStaticParam(&mTargetVMax_s, "TargetVMax");
    getStaticParam(&mTargetVMin_s, "TargetVMin");
}

void NavMoveNearTarget::updateTargetPos(sead::Vector3f* pos) {
    f32 distance = 0;
    if (!getApproachDistance(&distance))
        return;

    sead::Vector3f closest_pos;
    const bool is_on_nav_mesh = ksys::phys::HavokAI::instance()
                                    ->findClosestPos(&closest_pos, *mTargetPos_d, distance)
                                    .isValid();
    const f32 height = mTargetPos_d->y - closest_pos.y;
    if (*mTargetVMin_s <= height && height < *mTargetVMax_s && is_on_nav_mesh) {
        mTargetPos = closest_pos;
        if (pos)
            pos->set(closest_pos);
    } else if (pos) {
        pos->set(mTargetPos);
    }
}

bool NavMoveNearTarget::getApproachDistance(f32* distance) {
    auto* character = mActor->getNavMeshCharacter();
    if (!character)
        return false;

    const f32 range = act::getWeaponAttackRange(mActor, *mWeaponIdx_s);
    const f32 radius = sead::Mathf::max(range, character->getRadius());
    *distance = *mReachTargetArea_s + radius;
    return true;
}

}  // namespace uking::ai
