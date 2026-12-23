#include "Game/Actor/Behavior/behaviorEmitInterest.h"

namespace uking::behavior {

EmitInterest::EmitInterest(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

EmitInterest::~EmitInterest() = default;

bool EmitInterest::init_(sead::Heap* heap) {
    return true;
}

void EmitInterest::enter() {}

// FIXME: implement
void EmitInterest::calc() {}

void EmitInterest::leave() {}

void EmitInterest::loadParams() {
    getStaticParam(&mLevel_s, "Level");
    getStaticParam(&mIsTargetNPC_s, "IsTargetNPC");
}

}  // namespace uking::behavior
