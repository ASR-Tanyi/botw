#include "Game/Actor/Behavior/behaviorOnTrgGuardOffTargetXLinkCreate.h"

namespace uking::behavior {

OnTrgGuardOffTargetXLinkCreate::OnTrgGuardOffTargetXLinkCreate(const InitArg& arg)
    : OnTrgGuardOffTargetXLinkCreateBase(arg) {}

OnTrgGuardOffTargetXLinkCreate::~OnTrgGuardOffTargetXLinkCreate() = default;

bool OnTrgGuardOffTargetXLinkCreate::init_(sead::Heap* heap) {
    return OnTrgGuardOffTargetXLinkCreateBase::init_(heap);
}

void OnTrgGuardOffTargetXLinkCreate::enter() {
    OnTrgGuardOffTargetXLinkCreateBase::enter();
}

void OnTrgGuardOffTargetXLinkCreate::calc() {
    OnTrgGuardOffTargetXLinkCreateBase::calc();
}

void OnTrgGuardOffTargetXLinkCreate::leave() {
    OnTrgGuardOffTargetXLinkCreateBase::leave();
}

void OnTrgGuardOffTargetXLinkCreate::loadParams() {
    OnTrgGuardOffTargetXLinkCreateBase::loadParams();
}

// FIXME: implement
void OnTrgGuardOffTargetXLinkCreate::setXLinkMtx(sead::Matrix34f* mtx) {}

}  // namespace uking::behavior
