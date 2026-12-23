#include "Game/Actor/Behavior/behaviorViewLastAttackerPos.h"

namespace uking::behavior {

ViewLastAttackerPos::ViewLastAttackerPos(const InitArg& arg) : NeckControlBase(arg) {}

ViewLastAttackerPos::~ViewLastAttackerPos() = default;

bool ViewLastAttackerPos::init_(sead::Heap* heap) {
    return NeckControlBase::init_(heap);
}

void ViewLastAttackerPos::enter() {
    NeckControlBase::enter();
}

void ViewLastAttackerPos::calc() {
    NeckControlBase::calc();
}

void ViewLastAttackerPos::leave() {
    NeckControlBase::leave();
}

void ViewLastAttackerPos::loadParams() {
    NeckControlBase::loadParams();
}

// FIXME: implement
void ViewLastAttackerPos::calcLookAtPos(sead::Vector3f* pos) {}

}  // namespace uking::behavior
