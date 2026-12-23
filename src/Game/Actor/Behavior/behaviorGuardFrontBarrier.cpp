#include "Game/Actor/Behavior/behaviorGuardFrontBarrier.h"

namespace uking::behavior {

GuardFrontBarrier::GuardFrontBarrier(const InitArg& arg) : GuardFrontBarrierBase(arg) {}

GuardFrontBarrier::~GuardFrontBarrier() = default;

bool GuardFrontBarrier::init_(sead::Heap* heap) {
    return GuardFrontBarrierBase::init_(heap);
}

// FIXME: implement
void GuardFrontBarrier::enter() {}

// FIXME: implement
void GuardFrontBarrier::calc() {}

// FIXME: implement
void GuardFrontBarrier::leave() {}

void GuardFrontBarrier::loadParams() {
    GuardFrontBarrierBase::loadParams();
    getStaticParam(&mTgtName_s, "TgtName");
}

// FIXME: implement
void GuardFrontBarrier::calcBarrierMtx(sead::Matrix34f* mtx) {}

}  // namespace uking::behavior
