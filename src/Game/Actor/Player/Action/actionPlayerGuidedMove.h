#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class PlayerGuidedMove : public PlayerAction {
    SEAD_RTTI_OVERRIDE(PlayerGuidedMove, PlayerAction)
public:
    explicit PlayerGuidedMove(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool isChangeable() const override { return false; }

protected:
    void calc_() override;
    virtual bool getTargetPos(sead::Vector3f* pos) const { return false; }

    // static_param at offset 0x20
    const float* mDecSpdDist_s{};
    // dynamic_param at offset 0x28
    float* mStickValue_d{};
    // static_param at offset 0x30
    const float* mForceTurnDist_s{};
    f32 _38 = 1.0f;
    f32 _3c = 1.0f;
    f32 _40 = 99999.0f;
    s32 _44 = 0;
    bool _48 = true;
    sead::Vector3f mOffset = sead::Vector3f::zero;
};

}  // namespace uking::action
