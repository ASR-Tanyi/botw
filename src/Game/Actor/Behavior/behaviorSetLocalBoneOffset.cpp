#include "Game/Actor/Behavior/behaviorSetLocalBoneOffset.h"

namespace uking::behavior {

SetLocalBoneOffset::SetLocalBoneOffset(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

SetLocalBoneOffset::~SetLocalBoneOffset() = default;

// FIXME: implement
bool SetLocalBoneOffset::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SetLocalBoneOffset::enter() {}

void SetLocalBoneOffset::calc() {}

// FIXME: implement
void SetLocalBoneOffset::leave() {}

void SetLocalBoneOffset::loadParams() {
    getStaticParam(&mBoneName_s, "BoneName");
    getStaticParam(&mTransOffset_s, "TransOffset");
    getStaticParam(&mRotOffset_s, "RotOffset");
}

}  // namespace uking::behavior
