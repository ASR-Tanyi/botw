#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

class EnemyNoticeTerror : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyNoticeTerror, ksys::act::ai::Ai)
public:
    explicit EnemyNoticeTerror(const InitArg& arg);
    ~EnemyNoticeTerror() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    const int* mWaitTime_s{};
    // static_param at offset 0x40
    const float* mNoWarnDist_s{};
    // static_param at offset 0x48
    const float* mNoWarnHeightMin_s{};
    // static_param at offset 0x50
    const float* mNoWarnHeightMax_s{};
    // static_param at offset 0x58
    const float* mNoTerrorDist_s{};
    ksys::act::BaseProcLink mSourceActor;
    sead::Vector3f mSourcePos;
    bool _7c = false;
    ksys::act::BaseProcLink mPrevSourceActor;
    sead::Vector3f mPrevSourcePos;
    bool _9c = false;
    f32 mWaitTimer = 0.0f;
    s32 mWaitTimerMin = 0;
    s32 mWaitTimerMax = 0;
};

}  // namespace uking::ai
