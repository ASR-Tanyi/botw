#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class PriestBossBeamMove : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(PriestBossBeamMove, ksys::act::ai::Action)
public:
    explicit PriestBossBeamMove(const InitArg& arg);
    ~PriestBossBeamMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const int* mAtMinDamage_s{};
    // static_param at offset 0x28
    const int* mShieldDamage_s{};
    // static_param at offset 0x30
    const int* mContactWaitFrame_s{};
    // static_param at offset 0x38
    const float* mReflectDeccel_s{};
    // map_unit_param at offset 0x40
    const int* mAttackPower_m{};
    // map_unit_param at offset 0x48
    const int* mAttackPowerForPlayer_m{};
    // map_unit_param at offset 0x50
    const sead::Vector3f* mPosOffset_m{};
    sead::Vector3f _58;
    sead::Vector3f _64 = sead::Vector3f::ez;
    sead::Matrix34f _70;
    sead::Vector3f _a0 = sead::Vector3f::zero;
    f32 _ac = 0.5f;
    f32 _b0 = 0;
    f32 _b4 = 0;
    void* _b8{};
    void* _c0{};
    void* _c8{};
    bool _d0 = false;
    bool _d1 = false;
    bool _d2 = false;
    bool _d3 = false;
    bool _d4 = false;
};

}  // namespace uking::action
