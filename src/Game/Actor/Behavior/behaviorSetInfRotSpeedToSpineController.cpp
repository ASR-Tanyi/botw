#include "Game/Actor/Behavior/behaviorSetInfRotSpeedToSpineController.h"

namespace uking::behavior {

SetInfRotSpeedToSpineController::SetInfRotSpeedToSpineController(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

SetInfRotSpeedToSpineController::~SetInfRotSpeedToSpineController() = default;

bool SetInfRotSpeedToSpineController::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SetInfRotSpeedToSpineController::enter() {}

void SetInfRotSpeedToSpineController::calc() {}

// FIXME: implement
void SetInfRotSpeedToSpineController::leave() {}

void SetInfRotSpeedToSpineController::loadParams() {
    getStaticParam(&mRotSpeed_s, "RotSpeed");
}

}  // namespace uking::behavior
