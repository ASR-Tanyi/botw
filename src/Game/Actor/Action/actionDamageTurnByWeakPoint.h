#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class DamageTurnByWeakPoint : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(DamageTurnByWeakPoint, ksys::act::ai::Action)
public:
    explicit DamageTurnByWeakPoint(const InitArg& arg);
    ~DamageTurnByWeakPoint() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mTurnSpeed_s{};
    // static_param at offset 0x28
    const float* mPosReduceRatio_s{};
    // static_param at offset 0x30
    const float* mAngReduceRatio_s{};
    // static_param at offset 0x38
    sead::SafeString mASName_s{};
    sead::Vector3f _48 = sead::Vector3f::zero;
    sead::Matrix33f _54;
};

}  // namespace uking::action
