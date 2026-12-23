#pragma once

#include "Game/Actor/Behavior/behaviorNoSensorNoiseBase.h"

namespace uking::behavior {

class NoSensorWaterInNoise : public NoSensorNoiseBase {
    SEAD_RTTI_OVERRIDE(NoSensorWaterInNoise, NoSensorNoiseBase)
public:
    explicit NoSensorWaterInNoise(const InitArg& arg);

    void enter() override;
    void calc() override;

protected:
    bool mIsInWater = false;
};
KSYS_CHECK_SIZE_NX150(NoSensorWaterInNoise, 0x40);

}  // namespace uking::behavior
