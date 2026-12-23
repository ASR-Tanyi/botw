#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "Game/Actor/Camera/Action/actionCameraAction.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraMotorcycleLockOnEmpty : public CameraAction {
    SEAD_RTTI_OVERRIDE(CameraMotorcycleLockOnEmpty, CameraAction)
public:
    explicit CameraMotorcycleLockOnEmpty(const InitArg& arg);

protected:
    void enterImpl_() override;
    void calcImpl_() override;
    void leaveImpl_() override;
    void loadParamsImpl_() override;

    // static_param at offset 0x50
    const float* mSpeedMax_s{};
    // static_param at offset 0x58
    const float* mSpeedMin_s{};
    // static_param at offset 0x60
    const float* mLatitudeMin_s{};
    // static_param at offset 0x68
    const float* mLatitudeMax_s{};
    // static_param at offset 0x70
    const float* mAutoLatitudeSlow_s{};
    // static_param at offset 0x78
    const float* mAutoLatitudeFast_s{};
    // static_param at offset 0x80
    const float* mAutoLatitudeB2ICushion_s{};
    // static_param at offset 0x88
    const float* mAutoLngBaseCushion_s{};
    // static_param at offset 0x90
    const float* mAutoLngMaxRotSpeed_s{};
    // static_param at offset 0x98
    const float* mCameraRadiusSlow_s{};
    // static_param at offset 0xa0
    const float* mCameraRadiusFast_s{};
    // static_param at offset 0xa8
    const float* mCameraRadiusB2ICushion_s{};
    // static_param at offset 0xb0
    const float* mCameraFollowRotCushion_s{};
    // static_param at offset 0xb8
    const float* mCameraFollowPosCushionX_s{};
    // static_param at offset 0xc0
    const float* mCameraFollowPosCushionYUp_s{};
    // static_param at offset 0xc8
    const float* mCameraFollowPosCushionYDown_s{};
    // static_param at offset 0xd0
    const float* mCameraFollowPosCushionZ_s{};
    // static_param at offset 0xd8
    const float* mFovySlow_s{};
    // static_param at offset 0xe0
    const float* mFovyFast_s{};
    // static_param at offset 0xe8
    const float* mFovyBaseCushion_s{};
    // static_param at offset 0xf0
    const float* mSwitchingCushionRate_s{};
    // static_param at offset 0xf8
    const sead::Vector3f* mAtOffsetWorld_s{};
    // static_param at offset 0x100
    const sead::Vector3f* mAtOffsetLocal_s{};
    act::PolarCoord _108;
    f32 _114{};
    sead::Vector3f _118 = sead::Vector3f::zero;
    act::PolarCoord _124;
    f32 _130{};
    sead::Vector3f _134 = sead::Vector3f::zero;
    act::PolarCoord _140;
    f32 _14c{};
    sead::Vector3f _150 = sead::Vector3f::zero;
    f32 _15c{};
    f32 _160{};
    bool _164{};
    sead::Matrix34f _168 = sead::Matrix34f::ident;
    f32 _198{};
};

}  // namespace uking::action
