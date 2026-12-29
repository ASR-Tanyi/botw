#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace uking::act {

struct DieInfo {
    bool _0 = false;
    s32 _4 = 0;
};
KSYS_CHECK_SIZE_NX150(DieInfo, 0x8);

}  // namespace uking::act
