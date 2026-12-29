#pragma once

#include <math/seadMatrix.h>
#include "Game/Actor/Camera/Action/actionCameraEvent.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace uking::action {

class CameraEventAnimBase : public CameraEvent {
    SEAD_RTTI_OVERRIDE(CameraEventAnimBase, CameraEvent)
public:
    explicit CameraEventAnimBase(const InitArg& arg);
    // 0x0000007100757a78
    void resolveTargetActorLink();
    // 0x0000007100757c24
    void updateTargetActorMtx();

protected:
    bool handleMessage_(const ksys::Message* message) override;
    bool shouldSetCameraFlag4000() override { return false; }
    void enterEventImpl_() override;
    void calcEventImpl_() override;
    void leaveEventImpl_() override;
    void loadEventParamsImpl_() override;
    virtual void resetElapsedTime() {}
    virtual void updateElapsedTime() {}
    virtual f32 getElapsedTime() { return 0.0f; }
    virtual void getSceneName(sead::BufferedSafeString* name);
    virtual bool isAbsolute() { return false; }
    virtual s32 getTargetActor() { return 255; }
    virtual void initTargetActor() {}
    virtual const sead::SafeString& getActorName();
    virtual const sead::SafeString& getUniqueName();
    virtual s32 getTargetActorPosReferenceMode() { return 3; }
    virtual void initTargetActorPosReferenceMode() {}
    virtual s32 getTargetActorDirReferenceMode() { return 3; }
    virtual void initTargetActorDirReferenceMode() {}
    virtual bool isAccept1FrameDelay();
    void onTargetActorFound(const ksys::act::ActorLinkConstDataAccess* accessor);

    ksys::act::BaseProcLink _50;
    sead::Matrix34f _60 = sead::Matrix34f::ident;
    s32 _90{};
    f32 _94;
    f32 _98;
    f32 _9c;
    f32 _a0{};
    f32 _a4{};
    f32 _a8{};
    f32 _ac{};
    f32 _b0{};
    f32 _b4{};
    f32 _b8{};
    act::SineEaseTimer _c0;
    // dynamic_param at offset 0xe0
    sead::SafeString mSceneName_d{};
    // dynamic_param at offset 0xf0
    sead::SafeString mCameraName_d{};
    // dynamic_param at offset 0x100
    float* mStartFrame_d{};
    // dynamic_param at offset 0x108
    float* mEndFrame_d{};
    // dynamic_param at offset 0x110
    float* mDOFStartFrame_d{};
    // dynamic_param at offset 0x118
    float* mFocalLength_d{};
    // dynamic_param at offset 0x120
    float* mAperture_d{};
    // dynamic_param at offset 0x128
    float* mDOFBlurStart_d{};
    // dynamic_param at offset 0x130
    float* mDOFEndFrame_d{};
    // dynamic_param at offset 0x138
    float* mFocalLengthEnd_d{};
    // dynamic_param at offset 0x140
    float* mApertureEnd_d{};
    // dynamic_param at offset 0x148
    float* mDOFBlurEnd_d{};
    // dynamic_param at offset 0x150
    float* mOverwriteAtDist_d{};
    // dynamic_param at offset 0x158
    float* mInterpolateCount_d{};
    // dynamic_param at offset 0x160
    bool* mDOFUse_d{};
    // dynamic_param at offset 0x168
    bool* mOverwriteAt_d{};
    // dynamic_param at offset 0x170
    bool* mBgCheck_d{};
    bool _178{};
    bool _179{};
    bool _17a{};
};

}  // namespace uking::action
