#include "Game/Actor/Player/Action/actionPlayerTurnAndLookToObject.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerTurnAndLookToObject::PlayerTurnAndLookToObject(const InitArg& arg)
    : PlayerLookAtObject(arg) {}

PlayerTurnAndLookToObject::~PlayerTurnAndLookToObject() = default;

bool PlayerTurnAndLookToObject::init_(sead::Heap* heap) {
    return PlayerLookAtObject::init_(heap);
}

void PlayerTurnAndLookToObject::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerLookAtObject::enter_(params);
}

void PlayerTurnAndLookToObject::leave_() {
    if (auto* controller = getPlayer()->getCharacterController()) {
        controller->sub_7100F5EDD8(1.0f);
        controller->setAngularVelocity(sead::Vector3f::zero);
    }
}

void PlayerTurnAndLookToObject::loadParams_() {
    PlayerLookAtObject::loadParams_();
    getDynamicParam(&mIsUseSlowTurn_d, "IsUseSlowTurn");
    getDynamicParam(&mIsTurnToLookAtPos_d, "IsTurnToLookAtPos");
}

// NON_MATCHING: regalloc
void PlayerTurnAndLookToObject::calc_() {
    TurnAndLookToObjBase::calc_();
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
