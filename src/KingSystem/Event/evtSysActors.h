#pragma once

#include <prim/seadSafeString.h>

namespace ksys::evt {

// TODO: incomplete
class EventSysActors {
public:
    // 0x0000007100dc7c84
    bool finishedLoading();
    // 0x0000007100dc7f58
    bool sub_7100DC7F58(const sead::SafeString& name);
};

}  // namespace ksys::evt
