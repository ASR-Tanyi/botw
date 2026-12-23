#include "Game/Actor/Behavior/behaviorSetLocalBoneOffsetRandom.h"

namespace uking::behavior {

SetLocalBoneOffsetRandom::SetLocalBoneOffsetRandom(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

SetLocalBoneOffsetRandom::~SetLocalBoneOffsetRandom() = default;

// FIXME: implement
bool SetLocalBoneOffsetRandom::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SetLocalBoneOffsetRandom::enter() {}

void SetLocalBoneOffsetRandom::calc() {}

// FIXME: implement
void SetLocalBoneOffsetRandom::leave() {}

void SetLocalBoneOffsetRandom::loadParams() {
    getStaticParam(&mBoneName_s, "BoneName");
    getStaticParam(&mTransOffsetMax_s, "TransOffsetMax");
    getStaticParam(&mTransOffsetMin_s, "TransOffsetMin");
    getStaticParam(&mRotOffsetMax_s, "RotOffsetMax");
    getStaticParam(&mRotOffsetMin_s, "RotOffsetMin");
}

}  // namespace uking::behavior
