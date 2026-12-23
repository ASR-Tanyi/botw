#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Camera/Action/actionCameraEventPolarCoordPlayer.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraEventPolarCoordPlayerRel : public CameraEventPolarCoordPlayer {
    SEAD_RTTI_OVERRIDE(CameraEventPolarCoordPlayerRel, CameraEventPolarCoordPlayer)
public:
    explicit CameraEventPolarCoordPlayerRel(const InitArg& arg);

protected:
    void loadEventParamsImpl_() override;
    void initParams() override;
    void updateTargetActors() override;
    void applyReviseModeMaybe() override;
    f32 getLatitude() override;
    f32 getLongitude() override;
    f32 getRadius() override;
    f32 getFovy() override;
    void getAtPos(sead::Vector3f* pos) override;
    bool isInstant() override;
    f32 getRemainingRate() override;
    void getFirstActorPos(sead::Vector3f* pos) override;
    void getSecondActorPos(sead::Vector3f* pos) override;
    s32 getTargetActorIdx(s32 idx) override;
    s32 getIgnoreCollisionActorIdx() override;
    bool isRefreshCachedActorMtx() override { return false; }

    s32 _1dc = -1;
    s32 _1e0 = 3;
    s32 _1e4 = 1;
    s32 _1e8 = 1;
    act::SineEaseTimer _1f0;
    // dynamic_param at offset 0x210
    int* mOtherActor_d{};
    // dynamic_param at offset 0x218
    int* mAtCalcMode_d{};
    // dynamic_param at offset 0x220
    int* mFovyCalcMode_d{};
    // dynamic_param at offset 0x228
    int* mReviseMode_d{};
    // dynamic_param at offset 0x230
    int* mActorIgnoringCollision_d{};
    // dynamic_param at offset 0x238
    float* mLatOffset_d{};
    // dynamic_param at offset 0x240
    float* mLngOffset_d{};
    // dynamic_param at offset 0x248
    float* mRadiusOffset_d{};
    // dynamic_param at offset 0x250
    float* mFovyParam_d{};
    // dynamic_param at offset 0x258
    float* mTime_d{};
    // dynamic_param at offset 0x260
    bool* mReverseOrder_d{};
    // dynamic_param at offset 0x268
    sead::SafeString mActorNameForOtherActor_d{};
    // dynamic_param at offset 0x278
    sead::SafeString mUniqueNameForOtherActor_d{};
    // dynamic_param at offset 0x288
    sead::Vector3f* mAtParam_d{};
};

}  // namespace uking::action
