#pragma once

#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class ForkKeepRotateTurn : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ForkKeepRotateTurn, ksys::act::ai::Action)
public:
    explicit ForkKeepRotateTurn(const InitArg& arg);
    ~ForkKeepRotateTurn() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mMinRotSpd_s{};
    // static_param at offset 0x28
    const float* mEndAngle_s{};
    // dynamic_param at offset 0x30
    sead::Vector3f* mTargetPos_d{};
    sead::Matrix33f _38;
    ksys::VFRValue _5c;
};

}  // namespace uking::action
