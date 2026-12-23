#pragma once

#include "Game/Actor/Behavior/behaviorSwarmPatternBase.h"

namespace uking::behavior {

class NoisySwarmPattern : public SwarmPatternBase {
    SEAD_RTTI_OVERRIDE(NoisySwarmPattern, SwarmPatternBase)
public:
    explicit NoisySwarmPattern(const InitArg& arg);
    ~NoisySwarmPattern() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    void setSwarmPattern(uking::act::Swarm* swarm, f32 speed) override;

protected:
    const f32* mNoiseMax_s{};
};

}  // namespace uking::behavior
