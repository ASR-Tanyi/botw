#pragma once

#include <math/seadBoundBox.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class ChmVolRateCheckBlankOk : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(ChmVolRateCheckBlankOk, ksys::act::ai::Ai)
public:
    explicit ChmVolRateCheckBlankOk(const InitArg& arg);
    ~ChmVolRateCheckBlankOk() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    const float* mVolTh_s{};
    // static_param at offset 0x40
    const float* mDebugScale_s{};
    // static_param at offset 0x48
    const bool* mDebugDraw_s{};
    // static_param at offset 0x50
    const bool* mIsInvalidBreakJudge_s{};
    // map_unit_param at offset 0x58
    const int* mFreezeTarget_m{};
    // map_unit_param at offset 0x60
    const float* mIceBreakScale_m{};
    sead::BoundBox3f _68;
    s32 _80 = 1;
    sead::Vector3f _84;
    sead::Vector3f _90;
    sead::Vector3f _9c;
    sead::Vector3f _a8;
    sead::Vector3f _b4;
    sead::Vector3f _c0;
    sead::Vector3f _cc;
    sead::Vector3f _d8;
    sead::Vector3f _e4;
    sead::Vector3f _f0;
    f32 _fc = 0.0f;
    f32 _100 = 0.0f;
    bool _104 = true;
};

}  // namespace uking::ai
