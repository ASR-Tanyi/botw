#include "Game/Actor/Behavior/behaviorPlayerMoveNoise.h"
#include "Game/Actor/AI/aiActorUtil.h"

namespace uking::behavior {

PlayerMoveNoise::PlayerMoveNoise(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

void PlayerMoveNoise::enter() {}

// FIXME: implement
void PlayerMoveNoise::calc() {}

void PlayerMoveNoise::leave() {
    uking::ai::emitNoise(mActor, 0.0f, 1, false);
}

void PlayerMoveNoise::loadParams() {
    getStaticParam(&mNoiseValue_s, "NoiseValue");
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mMaxNoise_s, "MaxNoise");
    getStaticParam(&mIsVec3_s, "IsVec3");
}

}  // namespace uking::behavior
