#include "Game/Actor/Behavior/behaviorSandwormTeraPach.h"

namespace uking::behavior {

SandwormTeraPach::SandwormTeraPach(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

SandwormTeraPach::~SandwormTeraPach() = default;

bool SandwormTeraPach::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SandwormTeraPach::enter() {}

// FIXME: implement
void SandwormTeraPach::calc() {}

void SandwormTeraPach::leave() {}

void SandwormTeraPach::loadParams() {
    getStaticParam(&mNode1_s, "Node1");
}

}  // namespace uking::behavior
