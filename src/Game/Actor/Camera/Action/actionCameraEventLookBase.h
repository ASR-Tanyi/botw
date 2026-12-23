#pragma once

#include <math/seadMatrix.h>
#include "Game/Actor/Camera/Action/actionCameraEvent.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraEventLookBase : public CameraEvent {
    SEAD_RTTI_OVERRIDE(CameraEventLookBase, CameraEvent)
public:
    explicit CameraEventLookBase(const InitArg& arg);

protected:
    void enterEventImpl_() override;
    void calcEventImpl_() override;
    void loadEventParamsImpl_() override;
    virtual void initLookTarget() {}
    virtual void getLookTargetMtx(sead::Matrix34f* mtx) {}

    act::CameraState _4c;
    f32 mTimer{};
    void* _88{};
    f32 _90{};
    f32 _94{};
    f32 _98{};
    f32 _9c{};
    f32 _a0{};
    f32 _a4{};
    // dynamic_param at offset 0xa8
    float* mAngle_d{};
    // dynamic_param at offset 0xb0
    float* mNear_d{};
    // dynamic_param at offset 0xb8
    float* mMiddle_d{};
    // dynamic_param at offset 0xc0
    float* mFar_d{};
    // dynamic_param at offset 0xc8
    float* mLatMin_d{};
    // dynamic_param at offset 0xd0
    float* mLatMax_d{};
    // dynamic_param at offset 0xd8
    float* mFovyMin_d{};
    // dynamic_param at offset 0xe0
    float* mFovyMax_d{};
    // dynamic_param at offset 0xe8
    float* mCount_d{};
    // dynamic_param at offset 0xf0
    int* mLatMode_d{};
    // dynamic_param at offset 0xf8
    int* mReviseMode_d{};
    // dynamic_param at offset 0x100
    bool* mBaseAngleCamera_d{};
    // dynamic_param at offset 0x108
    bool* mBack_d{};
    // dynamic_param at offset 0x110
    bool* mBgHitJump_d{};
    bool _118{};
    u8 _119 = 2;
    u8 _11a = 2;
};

}  // namespace uking::action
