#include "Game/Actor/Behavior/behaviorOnAnimalSupportNrmCalcFrontRay.h"

namespace uking::behavior {

OnAnimalSupportNrmCalcFrontRay::OnAnimalSupportNrmCalcFrontRay(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

OnAnimalSupportNrmCalcFrontRay::~OnAnimalSupportNrmCalcFrontRay() = default;

bool OnAnimalSupportNrmCalcFrontRay::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void OnAnimalSupportNrmCalcFrontRay::enter() {}

void OnAnimalSupportNrmCalcFrontRay::calc() {}

// FIXME: implement
void OnAnimalSupportNrmCalcFrontRay::leave() {}

void OnAnimalSupportNrmCalcFrontRay::loadParams() {}

}  // namespace uking::behavior
