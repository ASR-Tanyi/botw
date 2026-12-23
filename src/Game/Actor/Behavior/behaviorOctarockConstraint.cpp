#include "Game/Actor/Behavior/behaviorOctarockConstraint.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::behavior {

OctarockConstraint::OctarockConstraint(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

OctarockConstraint::~OctarockConstraint() = default;

bool OctarockConstraint::init_(sead::Heap* heap) {
    return true;
}

void OctarockConstraint::enter() {
    if (auto* controller = mActor->getCharacterController())
        controller->getFlags118().set(0xc00);
}

void OctarockConstraint::calc() {}

void OctarockConstraint::leave() {
    if (auto* controller = mActor->getCharacterController())
        controller->getFlags118().reset(0xc00);
}

void OctarockConstraint::loadParams() {}

}  // namespace uking::behavior
