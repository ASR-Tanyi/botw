#include "Game/Actor/Behavior/behaviorGreatGoddesStatueLightEffect.h"

namespace uking::behavior {

GreatGoddesStatueLightEffect::GreatGoddesStatueLightEffect(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

GreatGoddesStatueLightEffect::~GreatGoddesStatueLightEffect() = default;

bool GreatGoddesStatueLightEffect::init_(sead::Heap* heap) {
    return true;
}

void GreatGoddesStatueLightEffect::enter() {}

// FIXME: implement
void GreatGoddesStatueLightEffect::calc() {}

void GreatGoddesStatueLightEffect::leave() {}

void GreatGoddesStatueLightEffect::loadParams() {
    getStaticParam(&mFlagName_s, "FlagName");
}

}  // namespace uking::behavior
