#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Camera/Action/actionCameraAction.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraTrackBase : public CameraAction {
    SEAD_RTTI_OVERRIDE(CameraTrackBase, CameraAction)
public:
    explicit CameraTrackBase(const InitArg& arg);

protected:
    bool initImpl_(sead::Heap* heap) override;
    void enterImpl_() override;
    void calcImpl_() override;
    void loadParamsImpl_() override;
    virtual bool initTrackImpl_(sead::Heap* heap) { return true; }
    virtual void enterTrackImpl_() {}
    virtual f32 getFitViewRateH() { return 0.8f; }
    virtual f32 getFitViewRateV() { return 0.8f; }
    virtual void updateAutoRotation();
    virtual void* getCameraCandidates() { return nullptr; }
    virtual const void* getCameraCandidatesConst() { return nullptr; }
    virtual void* getCandidateCheckers() { return nullptr; }
    virtual const void* getCandidateCheckersConst() { return nullptr; }
    virtual bool updateTargetPositions() { return true; }
    virtual void updateCurrentTarget();
    virtual void m53() {}
    virtual void m54() {}
    virtual bool getLatRateAndOffset(f32* rate, f32* offset) { return false; }
    virtual void updateInputState() {}
    virtual void updateMoveSound() {}
    virtual bool isLockOnActive() { return false; }
    virtual s32 calcCandidateIdx() { return -1; }
    virtual bool isValidCandidateIdx(s32 idx) { return false; }
    bool hasValidCandidate();

    sead::Vector3f _4c = sead::Vector3f::zero;
    sead::Vector3f _58 = sead::Vector3f::zero;
    sead::Vector3f _64 = sead::Vector3f::zero;
    sead::Vector3f _70 = sead::Vector3f::zero;
    sead::Vector3f _7c = sead::Vector3f::zero;
    sead::Vector3f _88 = sead::Vector3f::zero;
    act::PolarCoord _94;
    sead::Vector3f _a0 = sead::Vector3f::zero;
    act::PolarCoord _ac;
    f32 _b8{};
    f32 _bc{};
    f32 _c0{};
    f32 _c4{};
    f32 _c8{};
    f32 _cc{};
    f32 _d0{};
    f32 _d4{};
    f32 _d8{};
    f32 _dc{};
    f32 _e0{};
    f32 _e4{};
    f32 _e8{};
    f32 _ec{};
    f32 _f0{};
    s32 _f4 = -1;
    s32 _f8 = -1;
    // static_param at offset 0x100
    const float* mDistMin_s{};
    // static_param at offset 0x108
    const float* mDistMax_s{};
    // static_param at offset 0x110
    const float* mAtOffsetVNear_s{};
    // static_param at offset 0x118
    const float* mAtOffsetVFar_s{};
    // static_param at offset 0x120
    const float* mAtCus_s{};
    // static_param at offset 0x128
    const float* mAtOffsetCus_s{};
    // static_param at offset 0x130
    const float* mLatVDiffEffect_s{};
    // static_param at offset 0x138
    const float* mLatOffsetNear_s{};
    // static_param at offset 0x140
    const float* mLatOffsetFar_s{};
    // static_param at offset 0x148
    const float* mLatMin_s{};
    // static_param at offset 0x150
    const float* mLatMax_s{};
    // static_param at offset 0x158
    const float* mLatCus_s{};
    // static_param at offset 0x160
    const float* mLngNear_s{};
    // static_param at offset 0x168
    const float* mLngFar_s{};
    // static_param at offset 0x170
    const float* mLngMax_s{};
    // static_param at offset 0x178
    const float* mLngCus_s{};
    // static_param at offset 0x180
    const float* mRadiusNear_s{};
    // static_param at offset 0x188
    const float* mRadiusFar_s{};
    // static_param at offset 0x190
    const float* mRadiusCus_s{};
    // static_param at offset 0x198
    const float* mFovyNear_s{};
    // static_param at offset 0x1a0
    const float* mFovyFar_s{};
    // static_param at offset 0x1a8
    const float* mFovyCus_s{};
    f32 _1b0{};
    f32 _1b4{};
    f32 _1b8{};
    bool _1bc{};
    bool _1bd{};
    u8 _1be = 2;
};

}  // namespace uking::action
