#include "Game/Actor/Behavior/behaviorPlayerTriggerNoise.h"
#include "Game/Actor/AI/aiActorUtil.h"

namespace uking::behavior {

PlayerTriggerNoise::PlayerTriggerNoise(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

// FIXME: implement
void PlayerTriggerNoise::enter() {}

void PlayerTriggerNoise::calc() {
    if (_30)
        _30 = false;
    else
        uking::ai::emitNoise(mActor, 0.0f, 1, false);
}

void PlayerTriggerNoise::leave() {}

void PlayerTriggerNoise::loadParams() {
    getStaticParam(&mNoiseValue_s, "NoiseValue");
}

}  // namespace uking::behavior
