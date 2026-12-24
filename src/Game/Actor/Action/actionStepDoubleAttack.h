#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "Game/Actor/Damage/actDamageCallbacks.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class StepDoubleAttack : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(StepDoubleAttack, ksys::act::ai::Action)
public:
    explicit StepDoubleAttack(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool isChangeable() const override { return false; }

protected:
    void calc_() override;
    virtual s32 getAttackAttr() const { return 1; }

    // static_param at offset 0x20
    const int* mWeaponIdx_s{};
    // static_param at offset 0x28
    const float* mCloseDist_s{};
    // static_param at offset 0x30
    const float* mSpeed_s{};
    // static_param at offset 0x38
    const float* mRotSpd_s{};
    // static_param at offset 0x40
    const float* mJustAvoidSideDist_s{};
    // static_param at offset 0x48
    const float* mJustAvoidBackDist_s{};
    // static_param at offset 0x50
    const float* mJustAvoidAngle_s{};
    // dynamic_param at offset 0x58
    sead::Vector3f* mTargetPos_d{};
    act::IgnoreSmallHitDamageCallback mDamageCallback;
    ksys::VFRValue _88{0.0f};
    f32 _94 = 0;
    sead::Matrix33f mRotMtx;
    sead::Vector3f _bc{0, 0, 0};
    f32 _c8 = 0;
};

}  // namespace uking::action
