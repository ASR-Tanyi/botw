#include "Game/Actor/Behavior/behaviorOnChangeXLinkCreate.h"

namespace uking::behavior {

OnChangeXLinkCreate::OnChangeXLinkCreate(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

OnChangeXLinkCreate::~OnChangeXLinkCreate() = default;

bool OnChangeXLinkCreate::init_(sead::Heap* heap) {
    return true;
}

void OnChangeXLinkCreate::enter() {
    emitXLink();
}

void OnChangeXLinkCreate::calc() {}

void OnChangeXLinkCreate::leave() {}

void OnChangeXLinkCreate::loadParams() {
    getStaticParam(&mKey_s, "Key");
    getStaticParam(&mDoOnChangeAI_s, "DoOnChangeAI");
}

void OnChangeXLinkCreate::onChangeChild() {
    if (*mDoOnChangeAI_s)
        emitXLink();
}

// FIXME: implement
void OnChangeXLinkCreate::emitXLink() {}

}  // namespace uking::behavior
