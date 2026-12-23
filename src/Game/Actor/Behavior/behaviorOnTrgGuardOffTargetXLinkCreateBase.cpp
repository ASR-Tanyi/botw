#include "Game/Actor/Behavior/behaviorOnTrgGuardOffTargetXLinkCreateBase.h"

namespace uking::behavior {

OnTrgGuardOffTargetXLinkCreateBase::OnTrgGuardOffTargetXLinkCreateBase(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

OnTrgGuardOffTargetXLinkCreateBase::~OnTrgGuardOffTargetXLinkCreateBase() = default;

bool OnTrgGuardOffTargetXLinkCreateBase::init_(sead::Heap* heap) {
    return true;
}

void OnTrgGuardOffTargetXLinkCreateBase::enter() {}

// FIXME: implement
void OnTrgGuardOffTargetXLinkCreateBase::calc() {}

void OnTrgGuardOffTargetXLinkCreateBase::leave() {}

void OnTrgGuardOffTargetXLinkCreateBase::loadParams() {
    getStaticParam(&mKey_s, "Key");
}

}  // namespace uking::behavior
