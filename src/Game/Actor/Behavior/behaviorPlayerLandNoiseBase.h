#pragma once

#include "Game/Actor/Behavior/behaviorNoiseWithSensor.h"

namespace uking::behavior {

class PlayerLandNoiseBase : public NoiseWithSensor {
    SEAD_RTTI_OVERRIDE(PlayerLandNoiseBase, NoiseWithSensor)
public:
    explicit PlayerLandNoiseBase(const InitArg& arg);

    void enter() override;
    void calc() override;

protected:
    bool mIsOnGround = false;
};

}  // namespace uking::behavior
