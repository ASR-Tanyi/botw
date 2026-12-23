#include "Game/Actor/Behavior/behaviorGuardFrontBarrierBase.h"

namespace uking::behavior {

GuardFrontBarrierBase::GuardFrontBarrierBase(const InitArg& arg) : OnStateXLinkCreate(arg) {}

GuardFrontBarrierBase::~GuardFrontBarrierBase() = default;

bool GuardFrontBarrierBase::init_(sead::Heap* heap) {
    return OnStateXLinkCreate::init_(heap);
}

void GuardFrontBarrierBase::enter() {
    OnStateXLinkCreate::enter();
}

// FIXME: implement
void GuardFrontBarrierBase::calc() {}

void GuardFrontBarrierBase::leave() {
    OnStateXLinkCreate::leave();
}

void GuardFrontBarrierBase::loadParams() {
    OnStateXLinkCreate::loadParams();
}

// FIXME: implement
bool GuardFrontBarrierBase::shouldEmitXLink() {
    return true;
}

}  // namespace uking::behavior
