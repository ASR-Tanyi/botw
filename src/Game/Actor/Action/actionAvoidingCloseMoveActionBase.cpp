#include "Game/Actor/Action/actionAvoidingCloseMoveActionBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

AvoidingCloseMoveActionBase::AvoidingCloseMoveActionBase(const InitArg& arg)
    : AvoidingCloseMoveBase(arg) {}

AvoidingCloseMoveActionBase::~AvoidingCloseMoveActionBase() = default;

bool AvoidingCloseMoveActionBase::init_(sead::Heap* heap) {
    return AvoidingCloseMoveBase::init_(heap);
}

void AvoidingCloseMoveActionBase::enter_(ksys::act::ai::InlineParamPack* params) {
    AvoidingCloseMoveBase::enter_(params);

    auto* actor = mActor;
    const auto& velocity = actor->getVelocity();
    mMoveSpeed.value = mMoveSpeed.prev_value =
        sead::Mathf::sqrt(velocity.x * velocity.x + velocity.z * velocity.z);
    if (auto* controller = actor->getCharacterController()) {
        controller->sub_7100F60AE0();
        controller->setMoveSpeed(mMoveSpeed.value * 30.0f);
    }
}

void AvoidingCloseMoveActionBase::leave_() {
    AvoidingCloseMoveBase::leave_();
}

void AvoidingCloseMoveActionBase::loadParams_() {
    AvoidingCloseMoveBase::loadParams_();
}

void AvoidingCloseMoveActionBase::calc_() {
    AvoidingCloseMoveBase::calc_();
}

}  // namespace uking::action
