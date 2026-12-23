#pragma once

#include "Game/Actor/Behavior/behaviorNoSensorNoiseBase.h"
#include "KingSystem/ActorSystem/Awareness/actAITerror.h"

namespace uking::behavior {

class NoiseWithSensor : public NoSensorNoiseBase {
    SEAD_RTTI_OVERRIDE(NoiseWithSensor, NoSensorNoiseBase)
public:
    explicit NoiseWithSensor(const InitArg& arg);
    ~NoiseWithSensor() override;

    void loadParams() override;
    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void unregisterTerror();

protected:
    const f32* mSensorRadius_s{};
    ksys::act::AITerror mTerror{mActor};
};

}  // namespace uking::behavior
