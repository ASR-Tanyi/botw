#pragma once

#include "Game/Actor/Camera/Action/actionCameraEventAnimFlowBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraEventAnimFlow : public CameraEventAnimFlowBase {
    SEAD_RTTI_OVERRIDE(CameraEventAnimFlow, CameraEventAnimFlowBase)
public:
    explicit CameraEventAnimFlow(const InitArg& arg);

protected:
    void loadEventParamsImpl_() override;
    s32 getTargetActor() override;
    void initTargetActor() override;
    const sead::SafeString& getActorName() override;
    const sead::SafeString& getUniqueName() override;
    s32 getTargetActorPosReferenceMode() override;
    void initTargetActorPosReferenceMode() override;
    s32 getTargetActorDirReferenceMode() override;
    void initTargetActorDirReferenceMode() override;
    bool isAccept1FrameDelay() override;

    // dynamic_param at offset 0x180
    int* mTargetActor_d{};
    // dynamic_param at offset 0x188
    int* mTargetActorPosReferenceMode_d{};
    // dynamic_param at offset 0x190
    int* mTargetActorDirReferenceMode_d{};
    // dynamic_param at offset 0x198
    bool* mAccept1FrameDelay_d{};
    // dynamic_param at offset 0x1a0
    sead::SafeString mActorName_d{};
    // dynamic_param at offset 0x1b0
    sead::SafeString mUniqueName_d{};
    u8 mTargetActor = 4;
    u8 mPosReferenceMode = 4;
    u8 mDirReferenceMode = 4;
};

}  // namespace uking::action
