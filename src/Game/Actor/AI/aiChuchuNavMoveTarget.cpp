#include "Game/Actor/AI/aiChuchuNavMoveTarget.h"
#include "Game/Actor/actGravityUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

ChuchuNavMoveTarget::ChuchuNavMoveTarget(const InitArg& arg) : NavMoveTarget(arg) {}

ChuchuNavMoveTarget::~ChuchuNavMoveTarget() = default;

bool ChuchuNavMoveTarget::init_(sead::Heap* heap) {
    return NavMoveTarget::init_(heap);
}

void ChuchuNavMoveTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    NavMoveTarget::enter_(params);
    mVibrateCheck.setMemoryStep(*mWallHitTime_s * 0.5f);
    mVibrateCheck.setCheckFrame(*mWallHitTime_s);
    mVibrateCheck.reset();
}

void ChuchuNavMoveTarget::calc_() {
    NavMoveTarget::calc_();

    if (isCurrentChild("直進")) {
        sead::Vector3f pos;
        mActor->getMtx().getTranslation(pos);
        sead::Vector3f target_pos;
        updateTargetPos(&target_pos);

        sead::Vector3f dir = target_pos - pos;
        dir.y = 0;
        dir.normalize();
        sead::Vector3f front;
        act::getActorFrontOnGravityPlane(&front, mActor);
        if (dir.dot(front) >= sead::Mathf::cos(sead::Mathf::deg2rad(20)))
            mVibrateCheck.update(pos);
        else
            mVibrateCheck.reset();

        if (getCurrentChild()->isChangeable() && mVibrateCheck.hasStuckTimerEnded()) {
            ksys::act::ai::InlineParamPack child_params;
            child_params.addVec3(target_pos, "TargetPos", -1);
            changeChild("ジャンプ", &child_params);
        }
    } else if (isCurrentChild("移動")) {
        sead::Vector3f pos;
        mActor->getMtx().getTranslation(pos);
        sead::Vector3f target_pos;
        updateTargetPos(&target_pos);

        sead::Vector3f dir;
        if (auto* character = mActor->getNavMeshCharacter()) {
            character->getMoveVelocity(&dir);
            dir.y = 0;
            if (dir.x == 0 && dir.z == 0)
                character->getMoveDirMaybe(&dir);
        } else {
            dir = target_pos - pos;
            dir.y = 0;
        }
        const f32 speed = dir.normalize();
        sead::Vector3f front;
        act::getActorFrontOnGravityPlane(&front, mActor);
        if (dir.dot(front) >= sead::Mathf::cos(sead::Mathf::deg2rad(20)))
            mVibrateCheck.update(pos);
        else
            mVibrateCheck.reset();

        if (getCurrentChild()->isChangeable() && mVibrateCheck.hasStuckTimerEnded()) {
            sead::Vector3f jump_pos = target_pos;
            if (mActor->getNavMeshCharacter())
                jump_pos = dir * (speed * 5.0f) + pos;

            ksys::act::ai::InlineParamPack child_params;
            child_params.addVec3(jump_pos, "TargetPos", -1);
            changeChild("ジャンプ", &child_params);
        }
    } else {
        mVibrateCheck.reset();
    }
}

void ChuchuNavMoveTarget::leave_() {
    NavMoveTarget::leave_();
}

void ChuchuNavMoveTarget::loadParams_() {
    NavMoveTarget::loadParams_();
    getStaticParam(&mWallHitTime_s, "WallHitTime");
}

}  // namespace uking::ai
