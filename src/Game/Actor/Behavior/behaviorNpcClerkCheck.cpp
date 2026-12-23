#include "Game/Actor/Behavior/behaviorNpcClerkCheck.h"

namespace uking::behavior {

NpcClerkCheck::NpcClerkCheck(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

NpcClerkCheck::~NpcClerkCheck() = default;

bool NpcClerkCheck::init_(sead::Heap* heap) {
    return true;
}

void NpcClerkCheck::enter() {}

// FIXME: implement
void NpcClerkCheck::calc() {}

void NpcClerkCheck::leave() {}

void NpcClerkCheck::loadParams() {}

}  // namespace uking::behavior
