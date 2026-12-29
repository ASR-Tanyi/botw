#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace al {
class ByamlIter;
}

namespace ksys::res {
class Handle;
}

namespace ksys::evt {

/// Loads the music that is played during an event.
class EventBgmInfo {
public:
    EventBgmInfo();
    virtual ~EventBgmInfo();

    /// @param is_timeline  Whether the event is a timeline
    void init(const sead::SafeString& event_name, sead::Heap* heap, bool is_timeline,
              const al::ByamlIter& event_info, res::Handle* pack_handle);
    /// @return whether everything has been loaded.
    bool finishLoad(const sead::SafeString& event_name);

private:
    sead::Buffer<sead::FixedSafeString<64>> mBgmNames;
    /// Empty unless the event is a timeline.
    sead::FixedSafeString<64> mEventName{sead::SafeString::cEmptyString};
};
KSYS_CHECK_SIZE_NX150(EventBgmInfo, 0x70);

}  // namespace ksys::evt
