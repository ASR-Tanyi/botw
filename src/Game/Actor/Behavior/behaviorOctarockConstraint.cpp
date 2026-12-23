#include "Game/Actor/Behavior/behaviorOctarockConstraint.h"

namespace uking::behavior {

OctarockConstraint::OctarockConstraint(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

OctarockConstraint::~OctarockConstraint() = default;

bool OctarockConstraint::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void OctarockConstraint::enter() {}

void OctarockConstraint::calc() {}

// FIXME: implement
void OctarockConstraint::leave() {}

void OctarockConstraint::loadParams() {}

}  // namespace uking::behavior
