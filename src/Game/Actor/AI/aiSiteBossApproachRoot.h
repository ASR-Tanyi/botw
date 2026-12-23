#pragma once

#include <gsys/gsysModelAccessKey.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class SiteBossApproachRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SiteBossApproachRoot, ksys::act::ai::Ai)
public:
    explicit SiteBossApproachRoot(const InitArg& arg);
    ~SiteBossApproachRoot() override;

    bool isChangeable() const override { return true; }
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    const float* mCheckWallDist_s{};
    // static_param at offset 0x40
    const float* mApproachTime_s{};
    // static_param at offset 0x48
    const float* mEndDist_s{};
    // static_param at offset 0x50
    const float* mEndFarDist_s{};
    // static_param at offset 0x58
    const float* mAttackStartDist_s{};
    // static_param at offset 0x60
    const bool* mDoAttack_s{};
    // dynamic_param at offset 0x68
    bool* mIsMoveSide_d{};
    // dynamic_param at offset 0x70
    sead::Vector3f* mTargetPos_d{};
    bool _78 = false;
    bool _79 = true;
    ksys::Timer mApproachTimer;
    ksys::Timer _88;
    s32 _94 = 0;
    s32 _98 = 0;
    void* _a0 = nullptr;
    void* _a8 = nullptr;
    void* _b0 = nullptr;
    void* _b8 = nullptr;
    void* _c0 = nullptr;
    sead::Vector3f _c8{0, 0, 0};
    sead::Vector3f _d4{0, 0, 0};
    sead::Vector3f _e0{0, 0, 0};
    sead::Vector3f _ec{0, 0, 0};
    sead::Vector3f _f8{0, 0, 0};
    sead::Vector3f _104[5];
    sead::Vector3f _140[5];
    sead::Vector3f _17c[5];
    f32 _1b8[16];
    gsys::BoneAccessKeyEx mBoneKey;
    sead::Vector3f _230;
};

}  // namespace uking::ai
