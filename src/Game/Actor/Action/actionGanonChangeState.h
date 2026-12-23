#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class GanonChangeState : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(GanonChangeState, ksys::act::ai::Action)
public:
    explicit GanonChangeState(const InitArg& arg);
    ~GanonChangeState() override;

    bool isChangeable() const override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // dynamic_param at offset 0x20
    sead::Vector3f* mTargetPos_d{};
    bool _28{};
    s32 _2c{};
    sead::Vector3f _30 = sead::Vector3f::zero;
    f32 _60;
    f32 _64;
    f32 _68;
};

}  // namespace uking::action
