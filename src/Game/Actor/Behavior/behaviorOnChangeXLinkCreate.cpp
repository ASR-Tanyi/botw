#include "Game/Actor/Behavior/behaviorOnChangeXLinkCreate.h"

namespace uking::behavior {

OnChangeXLinkCreate::OnChangeXLinkCreate(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

OnChangeXLinkCreate::~OnChangeXLinkCreate() = default;

bool OnChangeXLinkCreate::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void OnChangeXLinkCreate::enter() {}

void OnChangeXLinkCreate::calc() {}

void OnChangeXLinkCreate::leave() {}

void OnChangeXLinkCreate::loadParams() {
    getStaticParam(&mKey_s, "Key");
    getStaticParam(&mDoOnChangeAI_s, "DoOnChangeAI");
}

// FIXME: implement
void OnChangeXLinkCreate::onChangeChild() {}

// FIXME: implement
void OnChangeXLinkCreate::emitXLink() {}

}  // namespace uking::behavior
