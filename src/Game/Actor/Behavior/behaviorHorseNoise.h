#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class HorseNoise : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(HorseNoise, ksys::act::ai::Behavior)
public:
    explicit HorseNoise(const InitArg& arg);
    ~HorseNoise() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const f32* mNoiseWait_s{};
    const f32* mNoiseCourbette_s{};
    const f32* mNoiseDamage_s{};
    const f32* mNoiseMoveShift_s{};
    const f32* mNoiseMoveBack_s{};
    const f32* mNoiseGear1_s{};
    const f32* mNoiseGear2_s{};
    const f32* mNoiseGear3_s{};
    const f32* mNoiseGearTop_s{};
};
KSYS_CHECK_SIZE_NX150(HorseNoise, 0x70);

}  // namespace uking::behavior
