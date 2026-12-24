#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <thread/seadAtomic.h>
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Flags that are updated every frame.
struct CameraStateFlags {
    enum Flag : u32 {
        _20 = 1 << 5,
        GroundSlopePitchValid = 1 << 19,
    };

    void set(u32 mask);
    bool isOffAll(u32 mask) const;
    bool isOn(u32 mask) const;
    void reset();
    void copy(const CameraStateFlags& other);

    u32 flags = 0;
};

/// Flags that are used to control the camera.
struct CameraControlFlags {
    enum Flag : u32 {
        NoCalc = 1 << 0,
        _100 = 1 << 8,
        PlayerHideOff = 1 << 10,
        LatchedActorTarget = 1 << 11,
        PermitGfxNear = 1 << 12,
        NearClipOverridden = 1 << 13,
        _4000 = 1 << 14,
        FarClipOverridden = 1 << 15,
        _10000 = 1 << 16,
        _20000 = 1 << 17,
        _80000 = 1 << 19,
        ConnectTypeSpecified = 1 << 20,
    };

    bool isOffAll(u32 mask) const;
    void set(u32 mask);
    void reset(u32 mask);
    bool isOn(u32 mask) const;
    void copy(const CameraControlFlags& other);

    u32 flags = 0;
};

struct CameraPose {
    sead::Matrix34f mtx;
    sead::Vector3f _30;
    sead::Vector3f _3c;
};
KSYS_CHECK_SIZE_NX150(CameraPose, 0x48);

/// The parameters of the camera that were in use when an event was started.
struct CameraControlSnapshot {
    bool isValid() const;

    /* 0x00 */ u8 _0[0x38];
    /* 0x38 */ sead::Atomic<s32> state = 2;
    /* 0x3c */ CameraPose pose;
};
KSYS_CHECK_SIZE_NX150(CameraControlSnapshot, 0x84);

struct SoundListenerParam {
    /* 0x0 */ u32 _0;
    /* 0x4 */ bool _4;
    /* 0x5 */ bool valid = false;
};

/// Holds the state of a camera and everything that modifies the state.
// TODO: incomplete
class CameraControlBlock {
public:
    CameraState& getState() { return mState; }
    const sead::Matrix34f& getMtx270() const { return _270; }
    sead::BitFlag16& getFlags7f8() { return _7f8; }
    const sead::BitFlag16& getFlags7fa() const { return _7fa; }
    void set816(bool value) { _816 = value; }
    void set81c(u8 value) { _81c = value; }
    CameraControlSnapshot& getSnapshot() { return mSnapshot; }
    const ksys::act::BaseProcLink& getLinkedActorTarget() const { return mLinkedActorTarget; }
    void restorePose() { mPose = mSnapshot.pose; }
    CameraControlFlags& getFlags() { return mFlags; }
    u8& getFramesSinceEvent() { return mFramesSinceEvent; }
    sead::BitFlag8& getFlags818() { return _818; }

    void resetFocusDists();

    f32 getNearClip() const;
    bool isNearClipOverridden() const;
    void setNearClip(f32 clip);
    void clearNearClipOverride();
    f32 getFarClip() const;
    void setFarClip(f32 clip);
    void clearFarClipOverride();

    void resetStateOffsets();
    void updateAttentionTargetLink();

    bool isFlagTriggered(u32 mask) const;
    void clearInterpolationFlags();
    // 0x000000710079bc98
    void latchLinkedActorTarget();
    void clearLatchedActorTarget();
    void setFlag20();

    /// @param rate Clamped to [0, 1]
    void setRate190(f32 rate);
    void resetRate190();
    bool isRate190Valid() const;

    void resetSunazarashiTurnParam();
    void invalidateSnapshot();
    void invalidateSoundListenerParam();

    bool hasReservedConnectTime() const;
    void setReservedConnectTime(f32 time);
    f32 getReservedConnectTime() const;
    void resetReservedConnectTime();
    bool hasConnectRateOverride() const;
    void setConnectRateOverride(f32 rate);
    void resetConnectRateOverride();

    void updateFlag10000();
    void setFocusDist(s32 idx, f32 dist);
    bool getFocusDist(f32* dist) const;

    bool isOnFlags80c(u8 mask) const;
    bool isOffFlags80c(u8 mask) const;
    void setFlags80c(u8 mask);
    void changeFlags80c(u8 mask, bool on);
    void resetFlags80c();

    bool isControlFlagTriggered(u32 mask) const;

private:
    /* 0x000 */ CameraState mState;
    /* 0x038 */ u8 _38[0x15c - 0x38];
    /* 0x15c */ f32 mNearClip;
    /* 0x160 */ f32 mFarClip;
    /* 0x164 */ u8 _164[0x170 - 0x164];
    /* 0x170 */ bool _170;
    /* 0x171 */ u8 _171[0x180 - 0x171];
    /* 0x180 */ bool _180;
    /* 0x181 */ u8 _181[0x190 - 0x181];
    /* 0x190 */ f32 _190;
    /* 0x194 */ u8 _194[0x1a0 - 0x194];
    /* 0x1a0 */ sead::Vector3f _1a0;
    /* 0x1ac */ u8 _1ac[0x1b8 - 0x1ac];
    /* 0x1b8 */ f32 mLatOffset;
    /* 0x1bc */ f32 mLngOffset;
    /* 0x1c0 */ sead::Vector2f _1c0;
    /* 0x1c8 */ u8 _1c8[0x1d0 - 0x1c8];
    /* 0x1d0 */ SineEaseTimer _1d0;
    /* 0x1f0 */ u8 _1f0[0x210 - 0x1f0];
    /* 0x210 */ ksys::act::BaseProcLink mAttentionTarget;
    /* 0x220 */ u8 _220[0x230 - 0x220];
    /* 0x230 */ ksys::act::BaseProcLink mLinkedActorTarget;
    /* 0x240 */ ksys::act::BaseProcLink mLatchedActorTarget;
    /* 0x250 */ u8 _250[0x270 - 0x250];
    /* 0x270 */ sead::Matrix34f _270;
    /* 0x2a0 */ u8 _2a0[0x39c - 0x2a0];
    /* 0x39c */ CameraPose mPose;
    /* 0x3e4 */ u8 _3e4[0x6f0 - 0x3e4];
    /* 0x6f0 */ sead::Vector3f mSunazarashiTurnParam;
    /* 0x6fc */ u8 _6fc[0x730 - 0x6fc];
    /* 0x730 */ CameraControlSnapshot mSnapshot;
    /* 0x7b4 */ SoundListenerParam mSoundListenerParam;
    /* 0x7c0 */ sead::SafeArray<ksys::act::BaseProcLink, 2> mEventActorLinks;
    /* 0x7e0 */ f32 mReservedConnectTime;
    /* 0x7e4 */ f32 mConnectRateOverride;
    /* 0x7e8 */ f32 mGroundSlopePitch;
    /* 0x7ec */ u8 _7ec[0x7f0 - 0x7ec];
    /* 0x7f0 */ sead::SafeArray<f32, 2> mFocusDists;
    /* 0x7f8 */ sead::BitFlag16 _7f8;
    /* 0x7fa */ sead::BitFlag16 _7fa;
    /* 0x7fc */ CameraStateFlags mStateFlags;
    /* 0x800 */ CameraStateFlags mPrevStateFlags;
    /* 0x804 */ CameraControlFlags mFlags;
    /* 0x808 */ CameraControlFlags mPrevFlags;
    /* 0x80c */ sead::BitFlag8 _80c;
    /* 0x80d */ u8 _80d[0x816 - 0x80d];
    /* 0x816 */ bool _816;
    /* 0x817 */ u8 mFramesSinceEvent;
    /* 0x818 */ sead::BitFlag8 _818;
    /* 0x819 */ u8 _819[0x81c - 0x819];
    /* 0x81c */ u8 _81c;
    /* 0x81d */ u8 _81d[0x820 - 0x81d];
};
KSYS_CHECK_SIZE_NX150(CameraControlBlock, 0x820);

}  // namespace uking::act
