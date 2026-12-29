#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadSafeArray.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Camera/CameraAnimPlayer.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Thread/Task.h"
#include "KingSystem/Utils/Types.h"

namespace al {
class ByamlIter;
}

namespace ksys::evt {

/// Loads and plays the camera animations of an event.
// TODO: incomplete
class CameraSystem {
public:
    enum class Status : s32 {
        Uninitialized = 0,
        Loading = 1,
        Parsing = 2,
        Loaded = 3,
        Failed = 4,
    };

    explicit CameraSystem(sead::Heap* heap);
    virtual ~CameraSystem();

    /// Loads the camera animation files asynchronously.
    void init(const char* event_name, const al::ByamlIter& event_info, res::Handle* pack_handle);
    /// @return true if the load completed (succeeded or failed), false if it is still ongoing.
    bool finishLoad();

    /// Starts a camera animation.
    /// @param name  Name of the animation file (without extension)
    /// @return false if there is no such animation.
    bool play(const sead::SafeString& name, const sead::Matrix34f& mtx);

    Status getStatus() const { return mStatus; }

    /// @return whether an action moves the camera back to the player.
    static bool isGameCameraAction(const sead::SafeString& action_name);
    /// @return whether an action plays a camera animation.
    static bool isCameraAnimAction(const sead::SafeString& action_name);

private:
    bool parseResources(void*);

    Status mStatus = Status::Uninitialized;
    sead::Buffer<res::Handle> mHandles;
    sead::Buffer<sead::FixedSafeString<32>> mNames;
    s32 mNumResources = 0;
    u8 _34[4];
    sead::SafeArray<sead::Vector3f, 32> _38;
    sead::SafeArray<f32, 32> _1b8;
    s32 _238 = 0;
    sead::Heap* mHeap;
    sead::FixedSafeString<32> mEventName;
    sead::Matrix34f _280;
    CameraAnimPlayer mPlayer;
    CameraAnimFlowPlayer* mFlowPlayer;
    TaskDelegateT<CameraSystem> mParseDelegate{this, &CameraSystem::parseResources};
};
KSYS_CHECK_SIZE_NX150(CameraSystem, 0x2e8);

}  // namespace ksys::evt
