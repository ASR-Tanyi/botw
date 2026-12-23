#pragma once

#include "Game/Actor/Camera/actCameraAccessor.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraEventOverwriteNear : public ksys::act::ai::Action, public act::CameraAccessor {
    SEAD_RTTI_OVERRIDE(CameraEventOverwriteNear, ksys::act::ai::Action)
public:
    explicit CameraEventOverwriteNear(const InitArg& arg);
    ~CameraEventOverwriteNear() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    // dynamic2_param at offset 0x30
    float* mNear_d{};
};

}  // namespace uking::action
