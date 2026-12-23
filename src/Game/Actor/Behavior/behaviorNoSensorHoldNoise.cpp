#include "Game/Actor/Behavior/behaviorNoSensorHoldNoise.h"

namespace uking::behavior {

NoSensorHoldNoise::NoSensorHoldNoise(const InitArg& arg) : NoSensorNoiseBase(arg) {}

void NoSensorHoldNoise::enter() {
    startNoise();
}

}  // namespace uking::behavior
