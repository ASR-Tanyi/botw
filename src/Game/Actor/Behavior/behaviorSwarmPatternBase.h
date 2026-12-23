#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::act {
class Swarm;
}  // namespace uking::act

namespace uking::behavior {

class SwarmPatternBase : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SwarmPatternBase, ksys::act::ai::Behavior)
public:
    explicit SwarmPatternBase(const InitArg& arg);
    ~SwarmPatternBase() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    virtual void setSwarmPattern(uking::act::Swarm* swarm, f32 speed);

protected:
    const f32* mSpeed_s{};
    const f32* mAccRateMin_s{};
    const f32* mAccRateMax_s{};
    const bool* mIsAutoMove_s{};
};

}  // namespace uking::behavior
