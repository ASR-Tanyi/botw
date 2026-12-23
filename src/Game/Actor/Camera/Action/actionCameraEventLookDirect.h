#pragma once

#include <math/seadMatrix.h>
#include "Game/Actor/Camera/Action/actionCameraEventLookBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraEventLookDirect : public CameraEventLookBase {
    SEAD_RTTI_OVERRIDE(CameraEventLookDirect, CameraEventLookBase)
public:
    explicit CameraEventLookDirect(const InitArg& arg);

protected:
    void loadEventParamsImpl_() override;
    void getLookTargetMtx(sead::Matrix34f* mtx) override;

    // dynamic_param at offset 0x120
    float* mPosX_d{};
    // dynamic_param at offset 0x128
    float* mPosY_d{};
    // dynamic_param at offset 0x130
    float* mPosZ_d{};
    // dynamic_param at offset 0x138
    float* mDirX_d{};
    // dynamic_param at offset 0x140
    float* mDirY_d{};
    // dynamic_param at offset 0x148
    float* mDirZ_d{};
};

}  // namespace uking::action
