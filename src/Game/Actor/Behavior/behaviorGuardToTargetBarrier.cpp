#include "Game/Actor/Behavior/behaviorGuardToTargetBarrier.h"

namespace uking::behavior {

GuardToTargetBarrier::GuardToTargetBarrier(const InitArg& arg) : GuardFrontBarrier(arg) {}

GuardToTargetBarrier::~GuardToTargetBarrier() = default;

bool GuardToTargetBarrier::init_(sead::Heap* heap) {
    return GuardFrontBarrier::init_(heap);
}

void GuardToTargetBarrier::enter() {
    GuardFrontBarrier::enter();
}

void GuardToTargetBarrier::calc() {
    GuardFrontBarrier::calc();
}

void GuardToTargetBarrier::leave() {
    GuardFrontBarrier::leave();
}

void GuardToTargetBarrier::loadParams() {
    GuardFrontBarrier::loadParams();
}

// FIXME: implement
void GuardToTargetBarrier::calcBarrierMtx(sead::Matrix34f* mtx) {}

}  // namespace uking::behavior
