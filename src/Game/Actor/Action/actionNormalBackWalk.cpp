#include "Game/Actor/Action/actionNormalBackWalk.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

NormalBackWalk::NormalBackWalk(const InitArg& arg) : BackWalkBase(arg) {}

NormalBackWalk::~NormalBackWalk() = default;

bool NormalBackWalk::init_(sead::Heap* heap) {
    return BackWalkBase::init_(heap);
}

void NormalBackWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    BackWalkBase::enter_(params);
    const f32 speed = mActor->getVelocity().length();
    mMoveSpeed.value = mMoveSpeed.prev_value = speed;
    if (auto* controller = mActor->getCharacterController()) {
        controller->setMoveSpeed(sead::Vector3f(speed, speed, speed).length() * 30.0f);
        act::setCharacterControllerFrontDir(controller, -mActor->getMtx().getBase(2));
    }
}

void NormalBackWalk::leave_() {
    BackWalkBase::leave_();
}

void NormalBackWalk::loadParams_() {
    BackWalkBase::loadParams_();
}

void NormalBackWalk::calc_() {
    BackWalkBase::calc_();
}

void NormalBackWalk::updateMoveWhileTurning(ksys::phys::CharacterController* controller) {
    mMoveSpeed.lerp(*mDecelRatio_s * *mSpeed_s, 0.1f);
    mMoveSpeed.updateStats();
    controller->setMoveSpeed(mMoveSpeed.value * 30.0f);
    act::setCharacterControllerFrontDir(controller, -mActor->getMtx().getBase(2));
}

void NormalBackWalk::updateMove(ksys::phys::CharacterController* controller) {
    mMoveSpeed.lerp(f32(*mSpeed_s), 0.08f);
    mMoveSpeed.updateStats();
    controller->setMoveSpeed(mMoveSpeed.value * 30.0f);
    act::setCharacterControllerFrontDir(controller, -mActor->getMtx().getBase(2));
}

}  // namespace uking::action
