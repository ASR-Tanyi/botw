#pragma once

#include "Game/Actor/Behavior/behaviorNoiseWithSensor.h"

namespace uking::behavior {

class TriggerNoise : public NoiseWithSensor {
    SEAD_RTTI_OVERRIDE(TriggerNoise, NoiseWithSensor)
public:
    explicit TriggerNoise(const InitArg& arg);

    void enter() override;
    void calc() override;

protected:
    bool mIsFirstCalc = false;
    bool mIsStopped = false;
};
KSYS_CHECK_SIZE_NX150(TriggerNoise, 0x108);

}  // namespace uking::behavior
