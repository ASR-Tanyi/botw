#include "Game/Actor/Behavior/behaviorXLinkCreateBase.h"

namespace uking::behavior {

XLinkCreateBase::XLinkCreateBase(const InitArg& arg) : OnStateXLinkCreate(arg) {}

XLinkCreateBase::~XLinkCreateBase() = default;

bool XLinkCreateBase::init_(sead::Heap* heap) {
    return OnStateXLinkCreate::init_(heap);
}

void XLinkCreateBase::enter() {
    OnStateXLinkCreate::enter();
    updateEmitterTransformBetweenPoints();
}

// FIXME: implement
void XLinkCreateBase::updateEmitterTransformBetweenPoints() {}

void XLinkCreateBase::calc() {
    OnStateXLinkCreate::calc();
    updateEmitterTransformBetweenPoints();
}

void XLinkCreateBase::leave() {
    OnStateXLinkCreate::leave();
}

void XLinkCreateBase::loadParams() {
    OnStateXLinkCreate::loadParams();
}

}  // namespace uking::behavior
