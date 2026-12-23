#include "Game/Actor/Action/actionNavMeshSwim.h"
#include "KingSystem/ActorSystem/actActor.h"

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

}  // namespace uking::action
