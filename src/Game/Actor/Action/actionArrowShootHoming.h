#pragma once

#include "Game/Actor/Action/actionArrowShootMove.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ArrowShootHoming : public ArrowShootMove {
    SEAD_RTTI_OVERRIDE(ArrowShootHoming, ArrowShootMove)
public:
    explicit ArrowShootHoming(const InitArg& arg);
    ~ArrowShootHoming() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x150
    const float* mSubAngMax_s{};
    // static_param at offset 0x158
    const float* mHomingRate_s{};
    // static_param at offset 0x160
    const float* mNearDist_s{};
    // dynamic_param at offset 0x168
    ksys::act::BaseProcLink* mTargetActor_d{};
    // dynamic_param at offset 0x170
    sead::Vector3f* mHomingTargetPos_d{};
    f32 _178{};
    f32 _17c{};
    f32 _180{};
    s32 _184{};
    s32 _188{};
    s32 _18c{};
    s32 _190{};
    s32 _194{};
    s32 _198{};
    s32 _19c{};
    s32 _1a0{};
    s32 _1a4{};
    s32 _1a8{};
    s32 _1ac{};
    s32 _1b0{};
    s32 _1b4{};
};

}  // namespace uking::action
