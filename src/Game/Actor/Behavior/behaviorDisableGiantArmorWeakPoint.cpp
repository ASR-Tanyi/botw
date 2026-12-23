#include "Game/Actor/Behavior/behaviorDisableGiantArmorWeakPoint.h"

namespace uking::behavior {

DisableGiantArmorWeakPoint::DisableGiantArmorWeakPoint(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

DisableGiantArmorWeakPoint::~DisableGiantArmorWeakPoint() = default;

bool DisableGiantArmorWeakPoint::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void DisableGiantArmorWeakPoint::enter() {}

void DisableGiantArmorWeakPoint::calc() {}

// FIXME: implement
void DisableGiantArmorWeakPoint::leave() {}

void DisableGiantArmorWeakPoint::loadParams() {
    getStaticParam(&mWeakPointIdx_s, "WeakPointIdx");
}

}  // namespace uking::behavior
