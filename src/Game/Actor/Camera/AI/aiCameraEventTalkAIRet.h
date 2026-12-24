#pragma once

#include "Game/Actor/Camera/AI/aiCameraEventTalk.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class CameraEventTalkAIRet : public CameraEventTalk {
    SEAD_RTTI_OVERRIDE(CameraEventTalkAIRet, CameraEventTalk)
public:
    explicit CameraEventTalkAIRet(const InitArg& arg);

protected:
    void loadEventParamsImpl_() override;
    f32 getHeightOffset() override;
    f32 getCount() override;
    void initSavePoint() override;
    void initCameraPose() override;
    void addManualParamsMaybe(ksys::act::ai::InlineParamPack* params) override;

    // static_param at offset 0x68
    const float* mHeightOffset_s{};
    // dynamic2_param at offset 0x70
    int* mSavePoint_d{};
    // dynamic2_param at offset 0x78
    float* mCount_d{};
    s32 mSavePointIdx = 0;
};

}  // namespace uking::ai
