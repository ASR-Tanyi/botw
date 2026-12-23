#pragma once

#include "Game/Actor/Camera/actCameraAccessor.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraEventReserveConnectTime : public ksys::act::ai::Action, public act::CameraAccessor {
    SEAD_RTTI_OVERRIDE(CameraEventReserveConnectTime, ksys::act::ai::Action)
public:
    explicit CameraEventReserveConnectTime(const InitArg& arg);
    ~CameraEventReserveConnectTime() override;

    void loadParams_() override;

protected:
    bool oneShot_() override;

    // dynamic2_param at offset 0x30
    float* mInterpolateTime_d{};
};

}  // namespace uking::action
