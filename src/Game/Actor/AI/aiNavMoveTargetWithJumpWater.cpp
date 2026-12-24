#include "Game/Actor/AI/aiNavMoveTargetWithJumpWater.h"
#include <limits>
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actGravityUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physHavokAI.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

static f32 getWaterDepth(ksys::act::Actor* actor) {
    if (!actor->get68f().load())
        return 0;
    const f32 y = actor->getMtx()(1, 3);
    return actor->get6f0() - y;
}

NavMoveTargetWithJumpWater::NavMoveTargetWithJumpWater(const InitArg& arg) : NavMoveTarget(arg) {}

NavMoveTargetWithJumpWater::~NavMoveTargetWithJumpWater() = default;

static bool getNavMeshMoveVelocity(sead::Vector3f* velocity, ksys::act::Actor* actor) {
    auto* character = actor->getNavMeshCharacter();
    if (!character)
        return false;
    character->getMoveVelocity(velocity);
    return true;
}

bool NavMoveTargetWithJumpWater::init_(sead::Heap* heap) {
    return NavMoveTarget::init_(heap);
}

void NavMoveTargetWithJumpWater::enter_(ksys::act::ai::InlineParamPack* params) {
    NavMoveTarget::enter_(params);
}

// NON_MATCHING: stack
void NavMoveTargetWithJumpWater::calc_() {
    NavMoveTarget::calc_();

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed() || !child->isChangeable())
        return;
    if (!isCurrentChild("移動") && !isCurrentChild("直進"))
        return;

    f32 check_distance = *mWaterCheckDist_s;
    if (check_distance < 0)
        check_distance = *mJumpDist_s;
    sead::Vector3f check_pos;
    calcLookAheadPos(&check_pos, check_distance);
    if (!shouldJump(check_pos))
        return;

    sead::Vector3f target_pos;
    calcLookAheadPos(&target_pos, *mJumpDist_s);
    ksys::act::ai::InlineParamPack child_params;
    child_params.addVec3(target_pos, "TargetPos", -1);
    changeChild("ジャンプ", &child_params);
}

// NON_MATCHING: the original destroys the face before the last comparison
bool NavMoveTargetWithJumpWater::shouldJump(const sead::Vector3f& pos) {
    auto* character = mActor->getNavMeshCharacter();
    if (!character)
        return false;

    const s32 material = character->getMaterial();
    if (material == 6 && getWaterDepth(mActor) >= *mInWaterDepth_s) {
        const auto face = ksys::phys::HavokAI::instance()->findClosestPos(nullptr, pos, 1.0f);
        if (!face.isValid())
            return false;
        if (face.getMaterial() != 6)
            return true;
        f32 depth;
        return calcWaterDepth(&depth, pos) && depth < *mInWaterDepth_s;
    }

    if (*mIsCheckDamage_s && material == 7 && getWaterDepth(mActor) >= *mInWaterDepth_s) {
        if (!mActor)
            return false;
        const auto face =
            ksys::phys::HavokAI::instance()->findClosestPos(nullptr, pos, mActor->get6f0() + 0.5f);
        if (!face.isValid())
            return false;
        if (face.getMaterial() != 7)
            return true;
        f32 depth;
        return calcWaterDepth(&depth, pos) && depth < *mInWaterDepth_s;
    }

    const auto face = ksys::phys::HavokAI::instance()->findClosestPos(nullptr, pos, 1.0f);
    if (!face.isValid() || face.getMaterial() != 6)
        return false;
    f32 depth;
    return !calcWaterDepth(&depth, pos) || depth >= *mInWaterDepth_s;
}

// NON_MATCHING: register allocation
void NavMoveTargetWithJumpWater::calcLookAheadPos(sead::Vector3f* pos, f32 distance) {
    sead::Vector3f actor_pos;
    mActor->getMtx().getTranslation(actor_pos);
    *pos = actor_pos;

    sead::Vector3f dir;
    if (isCurrentChild("直進") || !getNavMeshMoveVelocity(&dir, mActor))
        dir = getTargetPos() - actor_pos;

    sead::Vector3f up;
    act::getActorUpDir(&up, mActor);
    ksys::util::projectOnPlane(&dir, dir, up);
    dir.normalize();
    *pos += dir * distance;
}

void NavMoveTargetWithJumpWater::leave_() {
    NavMoveTarget::leave_();
}

void NavMoveTargetWithJumpWater::loadParams_() {
    NavMoveTarget::loadParams_();
    getStaticParam(&mJumpDist_s, "JumpDist");
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mWaterCheckDist_s, "WaterCheckDist");
    getStaticParam(&mIsCheckDamage_s, "IsCheckDamage");
}

bool NavMoveTargetWithJumpWater::isTargetReachable() {
    auto* actor = mActor;
    if (!actor)
        return false;
    if (getWaterDepth(actor) >= *mInWaterDepth_s)
        return act::checkNavMeshLineOfSightFromActor(actor, getTargetPos(), nullptr, 3.0f);
    return NavMoveTarget::isTargetReachable();
}

bool NavMoveTargetWithJumpWater::calcWaterDepth(f32* depth, const sead::Vector3f& pos) {
    if (mActor->sub_71011DB30C()) {
        f32 water_height;
        const s32 has_water = act::getWaterHeight(&water_height, pos);
        f32 terrain_height;
        const s32 has_terrain = act::getTerrainHeight(&terrain_height, pos);
        if (has_water == 2 && has_terrain == 2) {
            *depth = water_height - terrain_height;
            return true;
        }
        *depth = 0;
        return false;
    }

    const f32 min_depth = *mInWaterDepth_s;
    f32 water_height;
    act::getWaterHeight(&water_height, pos);
    sead::Vector3f start = pos;
    start.y = water_height;
    sead::Vector3f end = start;
    end.y -= min_depth;

    sead::Vector3f hit_pos;
    const bool hit = act::rayCastGround(start, end, 0, ksys::phys::RayCast::NormalCheckingMode::_0,
                                        &hit_pos, nullptr, nullptr);
    *depth = hit ? start.y - hit_pos.y : std::numeric_limits<f32>::infinity();
    const bool is_infinite = sead::Mathf::abs(*depth) > std::numeric_limits<f32>::max();
    return !is_infinite;
}

}  // namespace uking::ai
