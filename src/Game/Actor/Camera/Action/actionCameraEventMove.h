#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "Game/Actor/Camera/Action/actionCameraEvent.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::action {

class CameraEventMove : public CameraEvent {
    SEAD_RTTI_OVERRIDE(CameraEventMove, CameraEvent)
public:
    explicit CameraEventMove(const InitArg& arg);

protected:
    bool handleMessage_(const ksys::Message& message) override;
    void enterEventImpl_() override;
    void calcEventImpl_() override;
    void leaveEventImpl_() override;
    void loadEventParamsImpl_() override;

    act::CameraState _4c;
    act::CameraState _84;
    act::CameraState _bc;
    ksys::act::BaseProcLink _f8;
    ksys::act::BaseProcLink _108;
    sead::Matrix34f _118 = sead::Matrix34f::ident;
    sead::Matrix34f _148 = sead::Matrix34f::ident;
    sead::Vector3f _178 = sead::Vector3f::zero;
    sead::Matrix34f _184 = sead::Matrix34f::ident;
    s32 _1b4{};
    f32 _1b8 = 1.0f;
    act::PolarCoord _1bc;
    act::PolarCoord _1c8;
    f32 mTimer{};
    act::SineEaseTimer _1d8;
    // static_param at offset 0x1f8
    const int* mTargetActor_s{};
    // static_param at offset 0x200
    const int* mFrontBoneAxis_s{};
    // static_param at offset 0x208
    const int* mReviseModeRunning_s{};
    // static_param at offset 0x210
    const int* mReviseModeEnd_s{};
    // static_param at offset 0x218
    const float* mRadius_s{};
    // static_param at offset 0x220
    const float* mFovy_s{};
    // static_param at offset 0x228
    const bool* mFrontBoneAxisReverse_s{};
    // static_param at offset 0x230
    const bool* mCollisionInterpolateSkip_s{};
    // static_param at offset 0x238
    sead::SafeString mFrontBoneName_s{};
    // dynamic_param at offset 0x248
    float* mLat_d{};
    // dynamic_param at offset 0x250
    float* mLng_d{};
    // dynamic_param at offset 0x258
    float* mCount_d{};
    // dynamic_param at offset 0x260
    bool* mPlayerRelative_d{};
    // dynamic_param at offset 0x268
    bool* mStartCalcOnly_d{};
    // dynamic_param at offset 0x270
    bool* mUseImaginaryLineAngle_d{};
    // dynamic_param at offset 0x278
    bool* mCancelDrawOther_d{};
    // dynamic_param at offset 0x280
    bool* mLatReverse_d{};
    // dynamic_param at offset 0x288
    bool* mLngReverse_d{};
    // dynamic_param at offset 0x290
    bool* mNearSide_d{};
    // dynamic_param at offset 0x298
    sead::Vector3f* mOffset_d{};
    bool _2a0{};
    bool _2a1{};
    bool _2a2{};
    u8 _2a3 = 2;
    bool _2a4 = true;
    bool _2a5 = true;
};

}  // namespace uking::action
