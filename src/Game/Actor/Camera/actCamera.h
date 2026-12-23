#pragma once

#include <container/seadSafeArray.h>
#include <math/seadMatrix.h>
#include <prim/seadBitFlag.h>
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

// TODO: incomplete
class Camera : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(Camera, ksys::act::Actor)
public:
    explicit Camera(const CreateArg& arg);
    ~Camera() override;

    void saveSnapshotMaybe(u8 idx);
    void commitStateOffsets();

    CameraState& getState() { return mState; }
    const sead::Matrix34f& getMtxAd0() const { return _ad0; }
    sead::BitFlag16& getFlags1058() { return _1058; }
    u8& getFramesSinceEvent() { return mFramesSinceEvent; }
    sead::BitFlag8& getFlags1078() { return _1078; }

private:
    /* 0x083c */ u8 _83c[0x860 - 0x83c];
    /* 0x0860 */ CameraState mState;
    /* 0x0898 */ u8 _898[0xad0 - 0x898];
    /* 0x0ad0 */ sead::Matrix34f _ad0;
    /* 0x0b00 */ u8 _b00[0x1020 - 0xb00];
    /* 0x1020 */ sead::SafeArray<ksys::act::BaseProcLink, 2> mEventActorLinks;
    /* 0x1040 */ u8 _1040[0x1058 - 0x1040];
    /* 0x1058 */ sead::BitFlag16 _1058;
    /* 0x105a */ u8 _105a[0x1077 - 0x105a];
    /* 0x1077 */ u8 mFramesSinceEvent;
    /* 0x1078 */ sead::BitFlag8 _1078;
    /* 0x1079 */ u8 _1079;
    /* 0x107a */ u8 _107a;
    /* 0x107b */ u8 _107b[0x1428 - 0x107b];
};
KSYS_CHECK_SIZE_NX150(Camera, 0x1428);

}  // namespace uking::act
