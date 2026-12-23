#pragma once

#include "Game/Actor/Behavior/behaviorSwarmPatternBase.h"

namespace uking::behavior {

class SwarmPatternMovingSphere : public SwarmPatternBase {
    SEAD_RTTI_OVERRIDE(SwarmPatternMovingSphere, SwarmPatternBase)
public:
    explicit SwarmPatternMovingSphere(const InitArg& arg);
    ~SwarmPatternMovingSphere() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    void setSwarmPattern(uking::act::Swarm* swarm, f32 speed) override;

protected:
    const s32* mUseSubActorNum_s{};
    const f32* mRadius_s{};
    const f32* mCycleSpeed_s{};
    void* _60 = nullptr;
    s32 _68 = 0;
};
KSYS_CHECK_SIZE_NX150(SwarmPatternMovingSphere, 0x70);

}  // namespace uking::behavior
