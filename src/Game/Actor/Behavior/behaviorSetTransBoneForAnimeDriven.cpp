#include "Game/Actor/Behavior/behaviorSetTransBoneForAnimeDriven.h"

namespace uking::behavior {

SetTransBoneForAnimeDriven::SetTransBoneForAnimeDriven(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

SetTransBoneForAnimeDriven::~SetTransBoneForAnimeDriven() = default;

bool SetTransBoneForAnimeDriven::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SetTransBoneForAnimeDriven::enter() {}

void SetTransBoneForAnimeDriven::calc() {}

// FIXME: implement
void SetTransBoneForAnimeDriven::leave() {}

void SetTransBoneForAnimeDriven::loadParams() {
    getStaticParam(&mTransBoneName_s, "TransBoneName");
}

}  // namespace uking::behavior
