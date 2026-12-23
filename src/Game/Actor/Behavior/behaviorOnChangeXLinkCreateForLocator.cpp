#include "Game/Actor/Behavior/behaviorOnChangeXLinkCreateForLocator.h"

namespace uking::behavior {

OnChangeXLinkCreateForLocator::OnChangeXLinkCreateForLocator(const InitArg& arg)
    : OnChangeXLinkCreate(arg) {}

OnChangeXLinkCreateForLocator::~OnChangeXLinkCreateForLocator() = default;

// FIXME: implement
bool OnChangeXLinkCreateForLocator::init_(sead::Heap* heap) {
    return true;
}

void OnChangeXLinkCreateForLocator::enter() {
    OnChangeXLinkCreate::enter();
}

void OnChangeXLinkCreateForLocator::calc() {
    OnChangeXLinkCreate::calc();
}

void OnChangeXLinkCreateForLocator::leave() {
    OnChangeXLinkCreate::leave();
}

// FIXME: implement
void OnChangeXLinkCreateForLocator::emitXLink() {}

void OnChangeXLinkCreateForLocator::loadParams() {
    OnChangeXLinkCreate::loadParams();
    getStaticParam(&mEmitSourceType_s, "EmitSourceType");
    getStaticParam(&mTargetLocaterName_s, "TargetLocaterName");
}

}  // namespace uking::behavior
