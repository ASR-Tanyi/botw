#include "Game/Actor/Behavior/behaviorOnChangeXLinkCreateAtTarget.h"

namespace uking::behavior {

OnChangeXLinkCreateAtTarget::OnChangeXLinkCreateAtTarget(const InitArg& arg)
    : OnChangeXLinkCreate(arg) {}

OnChangeXLinkCreateAtTarget::~OnChangeXLinkCreateAtTarget() = default;

// FIXME: implement
bool OnChangeXLinkCreateAtTarget::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void OnChangeXLinkCreateAtTarget::getVolcanoEruptionTargetPosFromMainFieldMubin() {}

void OnChangeXLinkCreateAtTarget::enter() {
    OnChangeXLinkCreate::enter();
}

void OnChangeXLinkCreateAtTarget::calc() {
    OnChangeXLinkCreate::calc();
}

void OnChangeXLinkCreateAtTarget::leave() {
    OnChangeXLinkCreate::leave();
}

// FIXME: implement
void OnChangeXLinkCreateAtTarget::emitXLink() {}

void OnChangeXLinkCreateAtTarget::loadParams() {
    OnChangeXLinkCreate::loadParams();
    getStaticParam(&mTargetUniqueName_s, "TargetUniqueName");
}

}  // namespace uking::behavior
