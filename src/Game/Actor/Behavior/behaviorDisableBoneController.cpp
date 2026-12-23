#include "Game/Actor/Behavior/behaviorDisableBoneController.h"

namespace uking::behavior {

DisableBoneController::DisableBoneController(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

DisableBoneController::~DisableBoneController() = default;

bool DisableBoneController::init_(sead::Heap* heap) {
    return true;
}

void DisableBoneController::enter() {}

// FIXME: implement
void DisableBoneController::calc() {}

void DisableBoneController::leave() {}

void DisableBoneController::loadParams() {}

}  // namespace uking::behavior
