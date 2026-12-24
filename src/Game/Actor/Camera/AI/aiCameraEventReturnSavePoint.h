#pragma once

#include "Game/Actor/Camera/AI/aiCameraEvent.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class CameraEventReturnSavePoint : public CameraEvent {
    SEAD_RTTI_OVERRIDE(CameraEventReturnSavePoint, CameraEvent)
public:
    explicit CameraEventReturnSavePoint(const InitArg& arg);

protected:
    void enterEventImpl_(ksys::act::ai::InlineParamPack* params) override;
    void calcEventImpl_() override;
    void loadEventParamsImpl_() override;

    // static_param at offset 0x48
    const int* mSavePoint_s{};
    // dynamic2_param at offset 0x50
    int* mReviseMode_d{};
    // dynamic2_param at offset 0x58
    float* mCount_d{};
    // dynamic2_param at offset 0x60
    bool* mCollisionInterpolateSkip_d{};
    s32 mSavePointIdx = 0;
};

}  // namespace uking::ai
