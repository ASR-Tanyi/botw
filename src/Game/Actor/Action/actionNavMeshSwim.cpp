#include "Game/Actor/Action/actionNavMeshSwim.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

NavMeshSwim::NavMeshSwim(const InitArg& arg) : NavMeshMoveBase(arg) {}

NavMeshSwim::~NavMeshSwim() = default;

bool NavMeshSwim::init_(sead::Heap* heap) {
    return NavMeshMoveBase::init_(heap);
}

void NavMeshSwim::enter_(ksys::act::ai::InlineParamPack* params) {
    NavMeshMoveBase::enter_(params);
    mCCAccessor.changeMotionType(mActor->getCharacterController(), ksys::act::MotionType::Hover);
}

void NavMeshSwim::leave_() {
    mCCAccessor.resetMotionType(mActor->getCharacterController());
    NavMeshMoveBase::leave_();
}

void NavMeshSwim::loadParams_() {
    NavMeshMoveBase::loadParams_();
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mFloatDepth_s, "FloatDepth");
    getStaticParam(&mASName_s, "ASName");
}

void NavMeshSwim::calc_() {
    NavMeshMoveBase::calc_();
}

void NavMeshSwim::playMoveAS() {
    if (!mASName_s.isEmpty())
        playAS(mASName_s.cstr(), true, 0, 0, -1.0f);
}

void NavMeshSwim::applyMoveVelocity(ksys::phys::CharacterController* controller, f32 speed,
                                    const sead::Vector3f& dir) {
    sead::Vector3f velocity;
    controller->getLinearVelocity(&velocity);
    const f32 current_speed = velocity.y / 30.0f;
    f32 depth = 0;
    if (mActor->get68f()) {
        const f32 y = mActor->getMtx()(1, 3);
        depth = mActor->get6f0() - y;
    }
    f32 vertical_speed;
    ai::calcFloatVerticalSpeed(&vertical_speed, current_speed, depth, *mFloatDepth_s,
                               *mInWaterDepth_s, 0.1f, 30.0f, -1.0f);
    velocity = dir * speed;
    velocity.y += vertical_speed;
    act::setLinearVelocityPerFrame(controller, velocity);
}

}  // namespace uking::action
