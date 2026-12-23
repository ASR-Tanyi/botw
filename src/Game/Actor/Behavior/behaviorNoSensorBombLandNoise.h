#pragma once

#include "Game/Actor/Behavior/behaviorNoSensorNoiseBase.h"

namespace uking::behavior {

class NoSensorBombLandNoise : public NoSensorNoiseBase {
    SEAD_RTTI_OVERRIDE(NoSensorBombLandNoise, NoSensorNoiseBase)
public:
    explicit NoSensorBombLandNoise(const InitArg& arg);
    ~NoSensorBombLandNoise() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    f32 getNoiseLevel() const override;

protected:
    const s32* mNoNoiseFrame_s{};
    const f32* mLandNoiseValue_s{};
    const f32* mNoiseSpeed_s{};
    f32 mNoNoiseTimer = 0.0f;
    f32 _5c = 0.0f;
    bool mIsOnGround = false;
    bool mIsLandingNoise = false;
};
KSYS_CHECK_SIZE_NX150(NoSensorBombLandNoise, 0x68);

}  // namespace uking::behavior
