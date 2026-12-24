#pragma once

#include "Game/Actor/Camera/AI/aiCameraAI.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class CameraRoot : public CameraAI {
    SEAD_RTTI_OVERRIDE(CameraRoot, CameraAI)
public:
    explicit CameraRoot(const InitArg& arg);

protected:
    bool initImpl_(sead::Heap* heap) override;
    void enterImpl_(ksys::act::ai::InlineParamPack* params) override;
    void leaveImpl_() override;

    // 0x000000710078f434
    void resetStateOffsets();
    void updateHorseRideCameraFlag();

    u8 _48[0xc];
    f32 _54 = 0.0f;
    u8 mCameraType = 0x25;
    u8 mPrevCameraType = 0x25;
    /// 8: the camera of the player is used while riding a horse
    sead::BitFlag8 mFlags5a;
    u8 _5b = 0;
};

}  // namespace uking::ai
