#include "Game/Actor/Action/actionEscapeBackTurn.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

EscapeBackTurn::EscapeBackTurn(const InitArg& arg) : ActionEx(arg) {}

EscapeBackTurn::~EscapeBackTurn() = default;

bool EscapeBackTurn::isChangeable() const {
    return false;
}

void EscapeBackTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    ActionEx::enter_(params);
}

void EscapeBackTurn::leave_() {
    if (auto* controller = mActor->getCharacterController())
        controller->setAngularVelocity(sead::Vector3f::zero);
}

void EscapeBackTurn::loadParams_() {}

void EscapeBackTurn::calc_() {
    ActionEx::calc_();
}

}  // namespace uking::action
