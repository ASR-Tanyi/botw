#pragma once

#include "Game/Actor/Camera/Action/actionCameraEventAnimBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraEventAnim : public CameraEventAnimBase {
    SEAD_RTTI_OVERRIDE(CameraEventAnim, CameraEventAnimBase)
public:
    explicit CameraEventAnim(const InitArg& arg);

protected:
    void loadEventParamsImpl_() override;
    f32 getElapsedTime() override;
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
    int* mClipIndex_d{};
    // dynamic_param at offset 0x188
    int* mTargetActor_d{};
    // dynamic_param at offset 0x190
    int* mTargetActorPosReferenceMode_d{};
    // dynamic_param at offset 0x198
    int* mTargetActorDirReferenceMode_d{};
    // dynamic_param at offset 0x1a0
    bool* mAccept1FrameDelay_d{};
    // dynamic_param at offset 0x1a8
    sead::SafeString mActorName_d{};
    // dynamic_param at offset 0x1b8
    sead::SafeString mUniqueName_d{};
    u8 mTargetActor = 4;
    u8 mPosReferenceMode = 4;
    u8 mDirReferenceMode = 4;
};

}  // namespace uking::action
