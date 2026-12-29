#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::evt {

class EventResource;

// TODO: incomplete
class EventFlow {
public:
    enum class State : s32 {
        _0 = 0,
        _1 = 1,
        _2 = 2,
        _3 = 3,
        _4 = 4,
    };

    EventFlow();

    void setState4();
    void setState3();

    // 0x0000007100dc1078
    void unload(bool x);
    bool loadEventResource(bool x);

    EventResource* getResource() const { return mResource; }
    State getState() const { return mState; }

private:
    EventResource* mResource;
    State mState;
    s32 _c;
    sead::FixedSafeString<64> mEventName;
    sead::FixedSafeString<128> mEntryPointName;
    u8 _100[0x118 - 0x100];
    s32 _118;
    s32 mRefCount;
    bool _120;
    u8 _121[0x148 - 0x121];
};
KSYS_CHECK_SIZE_NX150(EventFlow, 0x148);

}  // namespace ksys::evt
