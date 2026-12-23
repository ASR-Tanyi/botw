#include "Game/Actor/Behavior/behaviorPlayerLandNoise.h"

namespace uking::behavior {

PlayerLandNoise::PlayerLandNoise(const InitArg& arg) : PlayerLandNoiseBase(arg) {}

PlayerLandNoise::~PlayerLandNoise() = default;

bool PlayerLandNoise::init_(sead::Heap* heap) {
    return NoiseWithSensor::init_(heap);
}

void PlayerLandNoise::enter() {
    PlayerLandNoiseBase::enter();
}

// FIXME: implement
void PlayerLandNoise::calc() {}

void PlayerLandNoise::leave() {
    NoiseWithSensor::leave();
}

void PlayerLandNoise::loadParams() {
    NoiseWithSensor::loadParams();
}

// FIXME: implement
f32 PlayerLandNoise::getNoiseLevel() const {
    return *mNoiseValue_s;
}

}  // namespace uking::behavior
