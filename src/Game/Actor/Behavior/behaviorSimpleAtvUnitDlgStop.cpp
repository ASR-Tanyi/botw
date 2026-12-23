#include "Game/Actor/Behavior/behaviorSimpleAtvUnitDlgStop.h"

namespace uking::behavior {

SimpleAtvUnitDlgStop::SimpleAtvUnitDlgStop(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

SimpleAtvUnitDlgStop::~SimpleAtvUnitDlgStop() = default;

// FIXME: implement
bool SimpleAtvUnitDlgStop::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SimpleAtvUnitDlgStop::enter() {}

void SimpleAtvUnitDlgStop::calc() {}

void SimpleAtvUnitDlgStop::leave() {}

void SimpleAtvUnitDlgStop::loadParams() {
    getAITreeVariable(&mSimpleDialogUnit_a, "SimpleDialogUnit");
}

}  // namespace uking::behavior
