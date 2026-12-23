#include "Game/Actor/Behavior/behaviorSandwormTeraUpdateTypeSetter.h"

namespace uking::behavior {

SandwormTeraUpdateTypeSetter::SandwormTeraUpdateTypeSetter(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

SandwormTeraUpdateTypeSetter::~SandwormTeraUpdateTypeSetter() = default;

bool SandwormTeraUpdateTypeSetter::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SandwormTeraUpdateTypeSetter::enter() {}

void SandwormTeraUpdateTypeSetter::calc() {}

// FIXME: implement
void SandwormTeraUpdateTypeSetter::leave() {}

void SandwormTeraUpdateTypeSetter::loadParams() {
    getStaticParam(&mUpdateType_s, "UpdateType");
}

}  // namespace uking::behavior
