#include "Game/Actor/Behavior/behaviorInvalidateCondition.h"

namespace uking::behavior {

InvalidateCondition::InvalidateCondition(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

InvalidateCondition::~InvalidateCondition() = default;

bool InvalidateCondition::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void InvalidateCondition::enter() {}

void InvalidateCondition::calc() {}

// FIXME: implement
void InvalidateCondition::leave() {}

void InvalidateCondition::loadParams() {
    getStaticParam(&mInvalidBurn_s, "InvalidBurn");
    getStaticParam(&mInvalidIce_s, "InvalidIce");
    getStaticParam(&mInvalidElectric_s, "InvalidElectric");
}

}  // namespace uking::behavior
