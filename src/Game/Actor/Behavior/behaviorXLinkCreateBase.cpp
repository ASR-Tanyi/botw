#include "Game/Actor/Behavior/behaviorXLinkCreateBase.h"

namespace uking::behavior {

XLinkCreateBase::XLinkCreateBase(const InitArg& arg) : OnStateXLinkCreate(arg) {}

XLinkCreateBase::~XLinkCreateBase() = default;

bool XLinkCreateBase::init_(sead::Heap* heap) {
    return OnStateXLinkCreate::init_(heap);
}

// FIXME: implement
void XLinkCreateBase::enter() {}

// FIXME: implement
void XLinkCreateBase::updateEmitterTransformBetweenPoints() {}

// FIXME: implement
void XLinkCreateBase::calc() {}

void XLinkCreateBase::leave() {
    OnStateXLinkCreate::leave();
}

void XLinkCreateBase::loadParams() {
    OnStateXLinkCreate::loadParams();
}

}  // namespace uking::behavior
