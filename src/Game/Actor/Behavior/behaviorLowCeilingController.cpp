#include "Game/Actor/Behavior/behaviorLowCeilingController.h"

namespace uking::behavior {

LowCeilingController::LowCeilingController(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

LowCeilingController::~LowCeilingController() = default;

// FIXME: implement
bool LowCeilingController::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void LowCeilingController::enter() {}

// FIXME: implement
void LowCeilingController::calc() {}

// FIXME: implement
void LowCeilingController::leave() {}

void LowCeilingController::loadParams() {
    getStaticParam(&mChangeFrame_s, "ChangeFrame");
    getStaticParam(&mReverseFrame_s, "ReverseFrame");
    getStaticParam(&mShapeName_s, "ShapeName");
}

}  // namespace uking::behavior
