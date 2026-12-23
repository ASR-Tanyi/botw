#pragma once

#include "Game/Actor/Behavior/behaviorNoisySwarmPattern.h"

namespace uking::behavior {

class SwarmPatternDisc : public NoisySwarmPattern {
    SEAD_RTTI_OVERRIDE(SwarmPatternDisc, NoisySwarmPattern)
public:
    explicit SwarmPatternDisc(const InitArg& arg);
    ~SwarmPatternDisc() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    void setSwarmPattern(uking::act::Swarm* swarm, f32 speed) override;

protected:
    const f32* mRadius_s{};
};
KSYS_CHECK_SIZE_NX150(SwarmPatternDisc, 0x58);

}  // namespace uking::behavior
