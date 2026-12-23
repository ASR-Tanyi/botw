#include "Game/Actor/Behavior/behaviorDisableCloth.h"

namespace uking::behavior {

DisableCloth::DisableCloth(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

DisableCloth::~DisableCloth() = default;

bool DisableCloth::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void DisableCloth::enter() {}

void DisableCloth::calc() {}

// FIXME: implement
void DisableCloth::leave() {}

void DisableCloth::loadParams() {}

}  // namespace uking::behavior
