#include "Game/Actor/Action/actionWaterFloatBase.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

WaterFloatBase::WaterFloatBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

WaterFloatBase::~WaterFloatBase() = default;

bool WaterFloatBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void WaterFloatBase::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void WaterFloatBase::leave_() {
    auto* actor = mActor;
    mCCAccessor.resetRigidBodyMotion(actor);
    mCCAccessor.resetMotionType(actor->getCharacterController());
}

void WaterFloatBase::loadParams_() {
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mFloatDepth_s, "FloatDepth");
    getStaticParam(&mFloatRadius_s, "FloatRadius");
    getStaticParam(&mFloatCycleTime_s, "FloatCycleTime");
    getStaticParam(&mChangeDepthSpeed_s, "ChangeDepthSpeed");
    getStaticParam(&mIsCheckWaterFall_s, "IsCheckWaterFall");
}

void WaterFloatBase::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
