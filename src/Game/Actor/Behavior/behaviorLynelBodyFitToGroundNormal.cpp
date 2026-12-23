#include "Game/Actor/Behavior/behaviorLynelBodyFitToGroundNormal.h"

namespace uking::behavior {

LynelBodyFitToGroundNormal::LynelBodyFitToGroundNormal(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

LynelBodyFitToGroundNormal::~LynelBodyFitToGroundNormal() = default;

bool LynelBodyFitToGroundNormal::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void LynelBodyFitToGroundNormal::enter() {}

void LynelBodyFitToGroundNormal::calc() {}

// FIXME: implement
void LynelBodyFitToGroundNormal::leave() {}

void LynelBodyFitToGroundNormal::loadParams() {
    getStaticParam(&mCorrectAngleMax_s, "CorrectAngleMax");
    getAITreeVariable(&mLynelBodyControlUnit_a, "LynelBodyControlUnit");
}

}  // namespace uking::behavior
