#pragma once

#include "Game/Actor/Behavior/behaviorNoisySwarmPattern.h"

namespace uking::behavior {

class SwarmPatternBeeAttack : public NoisySwarmPattern {
    SEAD_RTTI_OVERRIDE(SwarmPatternBeeAttack, NoisySwarmPattern)
public:
    explicit SwarmPatternBeeAttack(const InitArg& arg);
    ~SwarmPatternBeeAttack() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    void setSwarmPattern(uking::act::Swarm* swarm, f32 speed) override;

protected:
    const f32* mDepth_s{};
    const f32* mWidth_s{};
};
KSYS_CHECK_SIZE_NX150(SwarmPatternBeeAttack, 0x60);

}  // namespace uking::behavior
