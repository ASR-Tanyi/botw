#include "Game/Actor/Behavior/behaviorOffOcculutionCulling.h"

namespace uking::behavior {

OffOcculutionCulling::OffOcculutionCulling(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

OffOcculutionCulling::~OffOcculutionCulling() = default;

bool OffOcculutionCulling::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void OffOcculutionCulling::enter() {}

// FIXME: implement
void OffOcculutionCulling::calc() {}

// FIXME: implement
void OffOcculutionCulling::leave() {}

void OffOcculutionCulling::loadParams() {}

}  // namespace uking::behavior
