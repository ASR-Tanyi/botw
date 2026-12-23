#pragma once

#include "Game/Actor/Behavior/behaviorNoisySwarmPattern.h"

namespace uking::behavior {

class SwarmPatternDoubleRing : public NoisySwarmPattern {
    SEAD_RTTI_OVERRIDE(SwarmPatternDoubleRing, NoisySwarmPattern)
public:
    explicit SwarmPatternDoubleRing(const InitArg& arg);
    ~SwarmPatternDoubleRing() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    void setSwarmPattern(uking::act::Swarm* swarm, f32 speed) override;

protected:
    const f32* mRadius_s{};
    const f32* mCenterOffsetHalf_s{};
};
KSYS_CHECK_SIZE_NX150(SwarmPatternDoubleRing, 0x60);

}  // namespace uking::behavior
