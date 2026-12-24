#include "Game/Actor/AI/aiTargetPredictRotSpdTargetPos.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

TargetPredictRotSpdTargetPos::TargetPredictRotSpdTargetPos(const InitArg& arg)
    : TargetActorPos(arg) {}

TargetPredictRotSpdTargetPos::~TargetPredictRotSpdTargetPos() = default;

bool TargetPredictRotSpdTargetPos::init_(sead::Heap* heap) {
    return TargetActorPos::init_(heap);
}

void TargetPredictRotSpdTargetPos::enter_(ksys::act::ai::InlineParamPack* params) {
    TargetActorPos::enter_(params);
}

void TargetPredictRotSpdTargetPos::calc_() {
    TargetActorPos::calc_();
}

void TargetPredictRotSpdTargetPos::leave_() {
    TargetActorPos::leave_();
}

// NON_MATCHING: regalloc
void TargetPredictRotSpdTargetPos::getTargetPos(sead::Vector3f* pos) {
    *pos = getEnemyTargetPos(mActor);

    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    sead::Vector3f diff;
    diff.set(*pos);
    diff -= actor_pos;

    const auto& target_velocity = getEnemyTargetVelocity(mActor);
    sead::Vector3f velocity;
    velocity.set(target_velocity);
    sead::Vector3f dir;
    dir.set(diff);
    velocity.y = 0.0f;
    dir.y = 0.0f;
    dir.normalize();
    ksys::util::projectOnPlane(&velocity, velocity, dir);

    const f32 angle = sead::Vector2f(velocity.x, velocity.z).length() /
                      sead::Vector2f(diff.x, diff.z).length() * *mAddSpeed_s;
    const sead::Vector3f next_diff = *pos + target_velocity - actor_pos;
    const sead::Vector3f front = mActor->getMtx().getBase(2);
    ksys::util::rotateY(&diff,
                        next_diff.x * front.z - next_diff.z * front.x < 0.0f ? -angle : angle);
    *pos += diff;
}

void TargetPredictRotSpdTargetPos::loadParams_() {
    TargetActorPos::loadParams_();
    getStaticParam(&mAddSpeed_s, "AddSpeed");
}

}  // namespace uking::ai
