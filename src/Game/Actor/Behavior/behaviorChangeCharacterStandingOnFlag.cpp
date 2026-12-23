#include "Game/Actor/Behavior/behaviorChangeCharacterStandingOnFlag.h"

namespace uking::behavior {

ChangeCharacterStandingOnFlag::ChangeCharacterStandingOnFlag(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

ChangeCharacterStandingOnFlag::~ChangeCharacterStandingOnFlag() = default;

bool ChangeCharacterStandingOnFlag::init_(sead::Heap* heap) {
    return true;
}

void ChangeCharacterStandingOnFlag::enter() {}

// FIXME: implement
void ChangeCharacterStandingOnFlag::calc() {}

void ChangeCharacterStandingOnFlag::leave() {}

void ChangeCharacterStandingOnFlag::loadParams() {
    getStaticParam(&mChangeScaleLimit_s, "ChangeScaleLimit");
    getStaticParam(&mSetValue_s, "SetValue");
}

}  // namespace uking::behavior
