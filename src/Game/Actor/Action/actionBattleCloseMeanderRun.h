#pragma once

#include "Game/Actor/Action/actionBattleCloseMoveAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class BattleCloseMeanderRun : public BattleCloseMoveAction {
    SEAD_RTTI_OVERRIDE(BattleCloseMeanderRun, BattleCloseMoveAction)
public:
    explicit BattleCloseMeanderRun(const InitArg& arg);
    ~BattleCloseMeanderRun() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

protected:
    void calc_() override;
    void calcAvoidNearbyActorsOffset(sead::Vector3f* offset) override;
    f32 getSpeed() const override;
    virtual void playRunAS();

    // static_param at offset 0xa8
    const float* mMeanderWidth_s{};
    // static_param at offset 0xb0
    const float* mMeanderSpeed_s{};
    // static_param at offset 0xb8
    const float* mJumpUpSpeedReduceRatio_s{};
    s32 _c0{};
    f32 _c4{};
    f32 _c8{};
    f32 _cc{};
    f32 _d0{};
    f32 _d4{};
    f32 _d8{};
    f32 _dc{};
    s32 _e0{};
    s32 _e4{};
    s32 _e8{};
    s32 _ec{};
    s32 _f0{};
    s32 _f4{};
    bool _f8{};
    bool _f9{};
    bool _fa{};
};

}  // namespace uking::action
