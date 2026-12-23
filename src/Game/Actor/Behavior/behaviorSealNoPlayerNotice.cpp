#include "Game/Actor/Behavior/behaviorSealNoPlayerNotice.h"

namespace uking::behavior {

SealNoPlayerNotice::SealNoPlayerNotice(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

SealNoPlayerNotice::~SealNoPlayerNotice() = default;

bool SealNoPlayerNotice::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SealNoPlayerNotice::enter() {}

void SealNoPlayerNotice::calc() {}

// FIXME: implement
void SealNoPlayerNotice::leave() {}

void SealNoPlayerNotice::loadParams() {
    getAITreeVariable(&mSealNoPlayerAwnRequestCount_a, "SealNoPlayerAwnRequestCount");
}

}  // namespace uking::behavior
