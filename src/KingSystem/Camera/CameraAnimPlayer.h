#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace gsys {
class CameraAnimation;
}

namespace ksys {

/// Plays an animation flow (rtcamera), i.e. a camera animation that depends on actors.
// TODO: incomplete
class CameraAnimFlowPlayer {
public:
    CameraAnimFlowPlayer() {
        mFlow = nullptr;
        mOverriddenFlow = nullptr;
        mBaseMtx = sead::Matrix34f::ident;
        _100 = true;
        _101 = false;
        _50 = nullptr;
        _58 = 0;
        mTwist = 0;
        mFovy = 0;
        mFrame = -1;
    }

    // 0x0000007100d8bce4
    void setFrame(f32 frame);

    void setFlow(const void* flow) {
        mFlow = flow;
        _100 = true;
    }
    void setBaseMtx(sead::Matrix34f mtx) { mBaseMtx = mtx; }

    f32 getFrameCount() const;
    const sead::Vector3f& getPos() const { return mPos; }
    const sead::Vector3f& getAt() const { return mAt; }
    const f32& getTwist() const { return mTwist; }
    f32 getFovy() const { return mFovy; }

private:
    const void* mFlow;
    const void* mOverriddenFlow;
    sead::Matrix34f mBaseMtx;
    act::BaseProcLink _40;
    void* _50;
    s32 _58;
    sead::Vector3f mPos;
    sead::Vector3f mAt;
    f32 mTwist;
    f32 mFovy;
    f32 mFrame;
    u8 _80[0x100 - 0x80];
    bool _100;
    bool _101;
    sead::FixedSafeString<128> _108;
};
KSYS_CHECK_SIZE_NX150(CameraAnimFlowPlayer, 0x1a0);

/// Plays a camera animation or an animation flow.
class CameraAnimPlayer {
public:
    void setCurrentAnim(s32 scene_index, s32 camera_index, f32 frame);
    s32 searchSceneIndex(const sead::SafeString& name) const;
    s32 searchCameraIndex(s32 scene_index, const sead::SafeString& name) const;
    void setFrame(f32 frame);
    s32 getFrameCount() const;

    const sead::Vector3f& getPos() const;
    const sead::Vector3f& getAt() const;
    f32 getTwist() const;
    f32 getFovy() const;

    s32 getNumScenes() const;
    s32 getNumCameras(s32 scene_index) const;

    void setAnimation(gsys::CameraAnimation* animation) {
        mAnimation = animation;
        mFlowPlayer = nullptr;
    }
    void setFlowPlayer(CameraAnimFlowPlayer* player) {
        mFlowPlayer = player;
        mAnimation = nullptr;
    }

private:
    gsys::CameraAnimation* mAnimation = nullptr;
    CameraAnimFlowPlayer* mFlowPlayer = nullptr;
};

}  // namespace ksys
