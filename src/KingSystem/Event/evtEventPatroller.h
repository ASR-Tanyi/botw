#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::evt {

/// Debug utility that plays events one after another.
// TODO: incomplete
class EventPatroller {
public:
    // 0x0000007100dac6b8
    EventPatroller();

    // 0x0000007100dadcd0
    void preCalc();

private:
    u8 _0[0x110];
};
KSYS_CHECK_SIZE_NX150(EventPatroller, 0x110);

}  // namespace ksys::evt
