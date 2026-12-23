#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Action/actionBackStepBase.h"
#include "Game/Actor/Damage/actDamageCallbacks.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class BackStepAttack : public BackStepBase {
    SEAD_RTTI_OVERRIDE(BackStepAttack, BackStepBase)
public:
    explicit BackStepAttack(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void playStartAS() override;
    void playLoopAS() override;
    void playPreLandAS() override;
    void playEndAS() override;

    ksys::VFRValue _c8{0.0f};
    act::IgnoreSmallHitDamageCallback _d8;
    sead::Vector3f _100{0, 0, 0};
    f32 _10c{};
    // static_param at offset 0x110
    const int* mWeaponIdx_s{};
    // static_param at offset 0x118
    const float* mMoveDist_s{};
    // static_param at offset 0x120
    const float* mJustAvoidSideDist_s{};
    // static_param at offset 0x128
    const float* mJustAvoidBackDist_s{};
    // static_param at offset 0x130
    const float* mJustAvoidAngle_s{};
    s32 _138 = -1;
};

}  // namespace uking::action
