#pragma once

#include <prim/seadBitFlag.h>
#include "Game/Actor/Camera/actCameraControlBlock.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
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

    CameraControlBlock& getControlBlock() { return mControlBlock; }
    CameraState& getState() { return mControlBlock.getState(); }
    const sead::Matrix34f& getMtxAd0() const { return mControlBlock.getMtx270(); }
    sead::BitFlag16& getFlags1058() { return mControlBlock.getFlags7f8(); }
    u8& getFramesSinceEvent() { return mControlBlock.getFramesSinceEvent(); }
    sead::BitFlag8& getFlags1078() { return mControlBlock.getFlags818(); }

private:
    /* 0x083c */ u8 _83c[0x860 - 0x83c];
    /* 0x0860 */ CameraControlBlock mControlBlock;
    /* 0x1080 */ u8 _1080[0x1428 - 0x1080];
};
KSYS_CHECK_SIZE_NX150(Camera, 0x1428);

}  // namespace uking::act
