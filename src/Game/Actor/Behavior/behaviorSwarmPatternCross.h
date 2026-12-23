#pragma once

#include "Game/Actor/Behavior/behaviorNoisySwarmPattern.h"

namespace uking::behavior {

class SwarmPatternCross : public NoisySwarmPattern {
    SEAD_RTTI_OVERRIDE(SwarmPatternCross, NoisySwarmPattern)
public:
    explicit SwarmPatternCross(const InitArg& arg);
    ~SwarmPatternCross() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    void setSwarmPattern(uking::act::Swarm* swarm, f32 speed) override;

protected:
    const f32* mWidth_s{};
};
KSYS_CHECK_SIZE_NX150(SwarmPatternCross, 0x58);

}  // namespace uking::behavior
