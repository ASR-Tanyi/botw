#include "Game/Actor/Behavior/behaviorBeastGanonBgmStop.h"

namespace uking::behavior {

BeastGanonBgmStop::BeastGanonBgmStop(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

BeastGanonBgmStop::~BeastGanonBgmStop() = default;

bool BeastGanonBgmStop::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void BeastGanonBgmStop::enter() {}

void BeastGanonBgmStop::calc() {}

void BeastGanonBgmStop::leave() {}

void BeastGanonBgmStop::loadParams() {}

}  // namespace uking::behavior
