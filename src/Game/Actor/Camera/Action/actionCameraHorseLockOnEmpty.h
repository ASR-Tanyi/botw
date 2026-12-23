#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Camera/Action/actionCameraAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraHorseLockOnEmpty : public CameraAction {
    SEAD_RTTI_OVERRIDE(CameraHorseLockOnEmpty, CameraAction)
public:
    explicit CameraHorseLockOnEmpty(const InitArg& arg);

protected:
    void enterImpl_() override;
    void calcImpl_() override;
    void leaveImpl_() override;
    void loadParamsImpl_() override;

    f32 _4c{};
    f32 _50{};
    f32 _54{};
    f32 _58{};
    f32 _5c{};
    f32 _60{};
    s32 _64{};
    void* _68{};
    // static_param at offset 0x70
    const float* mLatSlow_s{};
    // static_param at offset 0x78
    const float* mLatFast_s{};
    // static_param at offset 0x80
    const float* mLatControlRangeUp_s{};
    // static_param at offset 0x88
    const float* mLatControlRangeDown_s{};
    // static_param at offset 0x90
    const float* mLatCus_s{};
    // static_param at offset 0x98
    const float* mLngControlRange_s{};
    // static_param at offset 0xa0
    const float* mLngCus_s{};
    // static_param at offset 0xa8
    const float* mRadiusSlow_s{};
    // static_param at offset 0xb0
    const float* mRadiusFast_s{};
    // static_param at offset 0xb8
    const float* mRadiusCus_s{};
    // static_param at offset 0xc0
    const sead::Vector3f* mWorldBaseOffset_s{};
    // static_param at offset 0xc8
    const sead::Vector3f* mPlayerBaseOffset_s{};
    // static_param at offset 0xd0
    const float* mAtHCus_s{};
    // static_param at offset 0xd8
    const float* mAtVCus_s{};
    // static_param at offset 0xe0
    const float* mFovySlow_s{};
    // static_param at offset 0xe8
    const float* mFovyFast_s{};
    // static_param at offset 0xf0
    const float* mFovyCus_s{};
    // static_param at offset 0xf8
    const float* mStartCus_s{};
    // static_param at offset 0x100
    const float* mSpeedMin_s{};
    // static_param at offset 0x108
    const float* mSpeedMax_s{};
};

}  // namespace uking::action
