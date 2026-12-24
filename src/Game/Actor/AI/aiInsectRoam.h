#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class InsectRoam : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(InsectRoam, ksys::act::ai::Ai)
public:
    explicit InsectRoam(const InitArg& arg);
    ~InsectRoam() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    void changeToWanderWalkChild();

    // static_param at offset 0x38
    const float* mTerritoryRadius_s{};
    // static_param at offset 0x40
    const float* mTerritoryRadiusRnd_s{};
    // static_param at offset 0x48
    const float* mMoveDist_s{};
    // static_param at offset 0x50
    const float* mMoveSpeed_s{};
    // dynamic_param at offset 0x58
    sead::Vector3f* mTargetPos_d{};
    bool _60 = false;
    f32 mTerritoryRadius = 0.0f;
    sead::Vector3f mMoveDir;
    sead::Vector3f mMovePos;
    sead::Vector3f _80;
    sead::Vector3f _8c;
    void* _98 = nullptr;
    f32 _a0 = 0.0f;
    ksys::Timer _a4;
};

}  // namespace uking::ai
