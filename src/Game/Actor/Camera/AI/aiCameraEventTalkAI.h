#pragma once

#include "Game/Actor/Camera/AI/aiCameraEventTalk.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class CameraEventTalkAI : public CameraEventTalk {
    SEAD_RTTI_OVERRIDE(CameraEventTalkAI, CameraEventTalk)
public:
    explicit CameraEventTalkAI(const InitArg& arg);

protected:
    void loadEventParamsImpl_() override;
    f32 getHeightOffset() override;
    bool isAutoMode() override;
    bool isNoConnect() override;
    // 0x000000710078e004
    void initCameraPose() override;

    // static_param at offset 0x68
    const float* mHeightOffset_s{};
    // dynamic2_param at offset 0x70
    bool* mCameraReset_d{};
    // dynamic2_param at offset 0x78
    bool* mNoConnect_d{};
};

}  // namespace uking::ai
