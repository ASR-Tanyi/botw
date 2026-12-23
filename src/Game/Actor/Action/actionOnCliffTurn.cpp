#include "Game/Actor/Action/actionOnCliffTurn.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

OnCliffTurn::OnCliffTurn(const InitArg& arg) : TurnBase(arg) {}

OnCliffTurn::~OnCliffTurn() = default;

bool OnCliffTurn::init_(sead::Heap* heap) {
    return TurnBase::init_(heap);
}

void OnCliffTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    TurnBase::enter_(params);
    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
    if (auto* controller = mActor->getCharacterController()) {
        mPrevState = controller->getState();
        controller->sub_7100F5F458(ksys::phys::CharacterState::Climbing);
    }
    mFlags.set(Flag::Changeable);
}

void OnCliffTurn::leave_() {
    TurnBase::leave_();
    if (auto* controller = mActor->getCharacterController())
        controller->sub_7100F5F458(mPrevState);
}

void OnCliffTurn::loadParams_() {
    TurnBase::loadParams_();
    getStaticParam(&mASName_s, "ASName");
}

void OnCliffTurn::calc_() {
    TurnBase::calc_();
}

void OnCliffTurn::getUpDir(sead::Vector3f* dir) {
    mActor->getMtx().getBase(*dir, 1);
}

void OnCliffTurn::getFrontDir(sead::Vector3f* dir) {
    mActor->getMtx().getBase(*dir, 2);
}

void OnCliffTurn::applyPosReduceRatio(f32 ratio) {
    if (auto* controller = mActor->getCharacterController())
        act::dampCharacterControllerLinearVelocity(controller, ratio);
}

}  // namespace uking::action
