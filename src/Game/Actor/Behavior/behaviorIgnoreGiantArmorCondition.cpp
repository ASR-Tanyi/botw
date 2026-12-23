#include "Game/Actor/Behavior/behaviorIgnoreGiantArmorCondition.h"

namespace uking::behavior {

IgnoreGiantArmorCondition::IgnoreGiantArmorCondition(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

IgnoreGiantArmorCondition::~IgnoreGiantArmorCondition() = default;

bool IgnoreGiantArmorCondition::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void IgnoreGiantArmorCondition::enter() {}

void IgnoreGiantArmorCondition::calc() {}

// FIXME: implement
void IgnoreGiantArmorCondition::leave() {}

void IgnoreGiantArmorCondition::loadParams() {
    getAITreeVariable(&mIgnoreGiantArmorCondition_a, "IgnoreGiantArmorCondition");
}

}  // namespace uking::behavior
