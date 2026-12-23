#include "Game/Actor/Behavior/behaviorDisableBoneController.h"
#include "Game/Actor/AI/aiActorUtil.h"

namespace uking::behavior {

DisableBoneController::DisableBoneController(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

DisableBoneController::~DisableBoneController() = default;

bool DisableBoneController::init_(sead::Heap* heap) {
    return true;
}

void DisableBoneController::enter() {}

void DisableBoneController::calc() {
    uking::ai::clearBoneControlLookAt(mActor);
}

void DisableBoneController::leave() {}

void DisableBoneController::loadParams() {}

}  // namespace uking::behavior
