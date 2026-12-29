#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>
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

    // 0x0000007100da3b8c
    explicit CameraSystem(sead::Heap* heap);
    virtual ~CameraSystem();

    /// Loads the camera animation files asynchronously.
    // 0x0000007100da3fe0
    void init(const char* event_name, const al::ByamlIter& event_info, res::Handle* pack_handle);
    /// @return true if the load completed (succeeded or failed), false if it is still ongoing.
    bool finishLoad();

    Status getStatus() const { return mStatus; }

private:
    bool parseResources(void*);

    Status mStatus = Status::Uninitialized;
    sead::Buffer<res::Handle> mHandles;
    sead::Buffer<sead::FixedSafeString<32>> mNames;
    s32 mNumResources = 0;
    u8 _34[0x238 - 0x34];
    s32 _238 = 0;
    sead::Heap* mHeap;
    sead::FixedSafeString<32> mEventName;
    sead::Matrix34f _280 = sead::Matrix34f::ident;
    void* _2b0 = nullptr;
    void* _2b8 = nullptr;
    void* _2c0 = nullptr;
    TaskDelegateT<CameraSystem> mParseDelegate{this, &CameraSystem::parseResources};
};
KSYS_CHECK_SIZE_NX150(CameraSystem, 0x2e8);

}  // namespace ksys::evt
