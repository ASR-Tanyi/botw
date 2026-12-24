#pragma once

#include "Game/Actor/AI/aiRailMoveRemains.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class DemoRailMoveRemains : public RailMoveRemains {
    SEAD_RTTI_OVERRIDE(DemoRailMoveRemains, RailMoveRemains)
public:
    explicit DemoRailMoveRemains(const InitArg& arg);
    ~DemoRailMoveRemains() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    f32 getSpeedScale() const override { return *mDynSpeedScale_d; }
    f32 getInitPosByRailRatio() const override { return *mDynInitPosByRailRatio_d; }

    // dynamic_param at offset 0x80
    float* mDynSpeedScale_d{};
    // dynamic_param at offset 0x88
    float* mDynInitPosByRailRatio_d{};
};

}  // namespace uking::ai
