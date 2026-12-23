#include "Game/Actor/Action/actionJumpTo.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

JumpTo::JumpTo(const InitArg& arg) : ksys::act::ai::Action(arg) {}

JumpTo::~JumpTo() = default;

bool JumpTo::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void JumpTo::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void JumpTo::leave_() {
    ksys::act::ai::Action::leave_();
}

void JumpTo::loadParams_() {
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mJumpGravity_s, "JumpGravity");
    getStaticParam(&mPosReduceRatioOnGround_s, "PosReduceRatioOnGround");
    getStaticParam(&mRotReduceRatioOnGround_s, "RotReduceRatioOnGround");
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void JumpTo::calc_() {
    ksys::act::ai::Action::calc_();
}

bool JumpTo::hasStartAS() const {
    return true;
}

bool JumpTo::hasJumpingAS() const {
    return true;
}

bool JumpTo::hasEndAS() const {
    return true;
}

void JumpTo::updateMoveVelocity() {
    auto* controller = mActor->getCharacterController();
    if (!controller)
        return;
    controller->setMoveSpeed(mMoveSpeed.value * 30.0f);
    act::setCharacterControllerFrontDir(controller, mMoveDir);
}

void JumpTo::applyPosReduceRatio() {
    auto* controller = mActor->getCharacterController();
    if (!controller)
        return;
    mMoveSpeed *= *mPosReduceRatioOnGround_s;
    mMoveSpeed.updateStats();
    controller->setMoveSpeed(mMoveSpeed.value * 30.0f);
    act::setCharacterControllerFrontDir(controller, mMoveDir);
}

void JumpTo::applyRotReduceRatio() {
    if (auto* controller = mActor->getCharacterController())
        act::dampCharacterControllerAngularVelocity(controller, *mRotReduceRatioOnGround_s);
}

void JumpTo::onLand() {}

const sead::Vector3f& JumpTo::getTargetPosOffset() const {
    return sead::Vector3f::zero;
}

bool JumpTo::isWaterDepthOverParam() const {
    const f32 min_depth = *mInWaterDepth_s;
    if (min_depth >= 0) {
        f32 depth = 0;
        if (mActor->get68f()) {
            const f32 y = mActor->getMtx()(1, 3);
            depth = mActor->get6f0() - y;
        }
        return depth >= min_depth;
    }
    return false;
}

}  // namespace uking::action
