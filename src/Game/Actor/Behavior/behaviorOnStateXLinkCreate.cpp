#include "Game/Actor/Behavior/behaviorOnStateXLinkCreate.h"

namespace uking::behavior {

OnStateXLinkCreate::OnStateXLinkCreate(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

OnStateXLinkCreate::~OnStateXLinkCreate() = default;

bool OnStateXLinkCreate::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void OnStateXLinkCreate::enter() {}

void OnStateXLinkCreate::calc() {}

void OnStateXLinkCreate::leave() {
    killXLinkHandlesAndEmit();
}

// FIXME: implement
void OnStateXLinkCreate::killXLinkHandlesAndEmit() {}

void OnStateXLinkCreate::loadParams() {
    getStaticParam(&mIsEndKill_s, "IsEndKill");
    getStaticParam(&mIsEndFade_s, "IsEndFade");
    getStaticParam(&mKey_s, "Key");
    getStaticParam(&mEndKey_s, "EndKey");
}

}  // namespace uking::behavior
