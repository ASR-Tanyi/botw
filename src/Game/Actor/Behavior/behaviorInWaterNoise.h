#pragma once

#include "Game/Actor/Behavior/behaviorNoiseWithSensor.h"

namespace uking::behavior {

class InWaterNoise : public NoiseWithSensor {
    SEAD_RTTI_OVERRIDE(InWaterNoise, NoiseWithSensor)
public:
    explicit InWaterNoise(const InitArg& arg);
    ~InWaterNoise() override;

    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
};
KSYS_CHECK_SIZE_NX150(InWaterNoise, 0x100);

}  // namespace uking::behavior
