#include "Game/Actor/Behavior/behaviorPlayerHoldNoise.h"
#include "Game/Actor/AI/aiActorUtil.h"

namespace uking::behavior {

PlayerHoldNoise::PlayerHoldNoise(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

void PlayerHoldNoise::enter() {}

// FIXME: implement
void PlayerHoldNoise::calc() {}

void PlayerHoldNoise::leave() {
    uking::ai::emitNoise(mActor, 0.0f, 1, false);
}

void PlayerHoldNoise::loadParams() {
    getStaticParam(&mNoiseValue_s, "NoiseValue");
}

}  // namespace uking::behavior
