#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ASPlayRotateTurnToTarget : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ASPlayRotateTurnToTarget, ksys::act::ai::Action)
public:
    explicit ASPlayRotateTurnToTarget(const InitArg& arg);
    ~ASPlayRotateTurnToTarget() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual void updateVelocity();

    // static_param at offset 0x20
    const float* mAngSpd_s{};
    // static_param at offset 0x28
    const bool* mIsJumpType_s{};
    // static_param at offset 0x30
    const bool* mIsChangeable_s{};
    // static_param at offset 0x38
    sead::SafeString mASName_s{};
    // dynamic_param at offset 0x48
    sead::Vector3f* mTargetPos_d{};
    sead::Vector3f _50 = sead::Vector3f::ey;
    s32 _5c{};
    s32 _60{};
    s32 _64{};
    f32 _68{};
    f32 _6c{};
    bool _70{};
};

}  // namespace uking::action
