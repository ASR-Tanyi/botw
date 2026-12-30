#include "Game/Actor/Player/Action/actionPlayerTurnInner.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerTurnInner::PlayerTurnInner(const InitArg& arg) : PlayerAction(arg) {}

PlayerTurnInner::~PlayerTurnInner() = default;

bool PlayerTurnInner::init_(sead::Heap* heap) {
    return PlayerAction::init_(heap);
}

void PlayerTurnInner::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    initTurnTarget();
    startTurn();
}

void PlayerTurnInner::leave_() {
    if (auto* controller = getPlayer()->getCharacterController()) {
        controller->sub_7100F5EDD8(1.0f);
        controller->setAngularVelocity(sead::Vector3f::zero);
    }
}

void PlayerTurnInner::initTurnTarget() {
    _20.e = sead::Vector3f::zero.e;
    getPlayer()->setLookAtTarget(true, 0, sead::Vector3f::zero, nullptr, sead::Vector3f::zero);
}

void PlayerTurnInner::loadParams_() {}

void PlayerTurnInner::calc_() {
    auto* controller = getPlayer()->getCharacterController();
    if (isFinished()) {
        if (controller)
            controller->setAngularVelocity(sead::Vector3f::zero);
        return;
    }
    if (isFailed()) {
        if (controller)
            controller->setAngularVelocity(sead::Vector3f::zero);
        return;
    }
    if (controller)
        updateTurn(controller);
}

}  // namespace uking::action
