#include "Game/Actor/Behavior/behaviorSealNoPlayerNotice.h"

namespace uking::behavior {

SealNoPlayerNotice::SealNoPlayerNotice(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

SealNoPlayerNotice::~SealNoPlayerNotice() = default;

bool SealNoPlayerNotice::init_(sead::Heap* heap) {
    return true;
}

void SealNoPlayerNotice::enter() {
    ++*mSealNoPlayerAwnRequestCount_a;
}

void SealNoPlayerNotice::calc() {}

void SealNoPlayerNotice::leave() {
    --*mSealNoPlayerAwnRequestCount_a;
}

void SealNoPlayerNotice::loadParams() {
    getAITreeVariable(&mSealNoPlayerAwnRequestCount_a, "SealNoPlayerAwnRequestCount");
}

}  // namespace uking::behavior
