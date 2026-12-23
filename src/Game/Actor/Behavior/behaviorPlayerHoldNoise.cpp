#include "Game/Actor/Behavior/behaviorPlayerHoldNoise.h"

namespace uking::behavior {

PlayerHoldNoise::PlayerHoldNoise(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

void PlayerHoldNoise::enter() {}

// FIXME: implement
void PlayerHoldNoise::calc() {}

// FIXME: implement
void PlayerHoldNoise::leave() {}

void PlayerHoldNoise::loadParams() {
    getStaticParam(&mNoiseValue_s, "NoiseValue");
}

}  // namespace uking::behavior
