#include "Game/Actor/Behavior/behaviorPlayerTriggerNoise.h"

namespace uking::behavior {

PlayerTriggerNoise::PlayerTriggerNoise(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

// FIXME: implement
void PlayerTriggerNoise::enter() {}

// FIXME: implement
void PlayerTriggerNoise::calc() {}

void PlayerTriggerNoise::leave() {}

void PlayerTriggerNoise::loadParams() {
    getStaticParam(&mNoiseValue_s, "NoiseValue");
}

}  // namespace uking::behavior
