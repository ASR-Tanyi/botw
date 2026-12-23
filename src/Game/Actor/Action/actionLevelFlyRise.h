#pragma once

#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class LevelFlyRise : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(LevelFlyRise, ksys::act::ai::Action)
public:
    explicit LevelFlyRise(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mHeight_s{};
    // static_param at offset 0x28
    const float* mSpeed_s{};
    // static_param at offset 0x30
    const float* mPosReduceRatio_s{};
    // static_param at offset 0x38
    const float* mRotRatio_s{};
    // static_param at offset 0x40
    sead::SafeString mASName_s{};
    ksys::VFRValue _50;
    sead::Matrix33f mRotMtx;
    f32 _80;
    f32 _84;
    f32 _88;
    ksys::Timer mTimer;
    f32 _98 = 0;
    ksys::act::CCAccessor mCCAccessor;
};

}  // namespace uking::action
