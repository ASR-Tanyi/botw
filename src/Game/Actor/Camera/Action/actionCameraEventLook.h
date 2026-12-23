#pragma once

#include <math/seadMatrix.h>
#include "Game/Actor/Camera/Action/actionCameraEventLookBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::action {

class CameraEventLook : public CameraEventLookBase {
    SEAD_RTTI_OVERRIDE(CameraEventLook, CameraEventLookBase)
public:
    explicit CameraEventLook(const InitArg& arg);

protected:
    void loadEventParamsImpl_() override;
    void initLookTarget() override;
    void getLookTargetMtx(sead::Matrix34f* mtx) override;

    ksys::act::BaseProcLink _120;
    // dynamic_param at offset 0x130
    sead::SafeString mTargetUniqueName_d{};
    s32 _140{};
};

}  // namespace uking::action
