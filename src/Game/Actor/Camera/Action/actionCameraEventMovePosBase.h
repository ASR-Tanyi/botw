#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/Camera/Action/actionCameraEvent.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace uking::action {

class CameraEventMovePosBase : public CameraEvent {
    SEAD_RTTI_OVERRIDE(CameraEventMovePosBase, CameraEvent)
public:
    explicit CameraEventMovePosBase(const InitArg& arg);

protected:
    struct MovePattern {
        const f32* at_x{};
        const f32* at_y{};
        const f32* at_z{};
        const f32* pos_x{};
        const f32* pos_y{};
        const f32* pos_z{};
        const f32* fovy{};
        const bool* use{};
    };

    bool handleMessage_(const ksys::Message& message) override;
    void enterEventImpl_() override;
    void calcEventImpl_() override;
    void loadEventParamsImpl_() override;
    virtual f32 getPatternFovy(const MovePattern& pattern) { return 0.0f; }
    virtual bool isAccept1FrameDelay() { return true; }
    void acquireTargetActor1Link(const ksys::act::ActorLinkConstDataAccess* accessor);
    void acquireTargetActor2Link(const ksys::act::ActorLinkConstDataAccess* accessor);

    act::CameraState _4c;
    act::CameraState _84;
    act::CameraState _bc;
    act::CameraState _f4;
    act::CameraState _12c;
    s8 _164 = -1;
    s8 _165 = -1;
    s8 _166 = -1;
    s8 _167 = -1;
    ksys::act::BaseProcLink _168;
    ksys::act::BaseProcLink _178;
    sead::Matrix34f _188 = sead::Matrix34f::ident;
    sead::Matrix34f _1b8 = sead::Matrix34f::ident;
    sead::Vector3f _1e8 = sead::Vector3f::zero;
    sead::Vector3f _1f4 = sead::Vector3f::zero;
    f32 mTimer{};
    act::SineEaseTimer _208;
    f32 _228{};
    f32 _22c{};
    MovePattern _230;
    const int* mTargetActor1{};
    const int* mTargetActor2{};
    const int* mAtAppendMode{};
    const int* mPosAppendMode{};
    const int* mFovyAppendMode{};
    const int* mMotionMode{};
    const int* mBaseMode_s{};
    // dynamic_param at offset 0x2a8
    int* mReviseModeEnd_d{};
    // dynamic_param at offset 0x2b0
    float* mLatShiftRange_d{};
    // dynamic_param at offset 0x2b8
    float* mLngShiftRange_d{};
    // dynamic_param at offset 0x2c0
    int* mActorIgnoringCollision_d{};
    float* mCount_d{};
    float* mCushion_d{};
    bool* mStartCalcOnly_d{};
    bool* mCollisionInterpolateSkip_d{};
    sead::SafeString mActorName1{};
    sead::SafeString mActorName2{};
    sead::SafeString mUniqueName1{};
    sead::SafeString mUniqueName2{};
    sead::SafeString mGameDataVec3fCameraPos{};
    sead::SafeString mGameDataVec3fCameraAt{};
    f32 _348{};
    f32 _34c{};
    s32 _350 = -1;
    bool _354{};
    bool _355{};
    sead::BitFlag8 _356{};
    u8 _357 = 2;
    u8 _358 = 2;
    u8 _359 = 4;
    u8 _35a = 4;
    u8 _35b = 2;
    u8 _35c = 2;
    u8 _35d = 2;
    u8 _35e = 3;
    u8 _35f = 3;
};

}  // namespace uking::action
