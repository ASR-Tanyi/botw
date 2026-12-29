#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace uking::act {

struct DieInfo {
    // FIXME: figure out what the values are.
    struct Type {
        explicit Type(s32 value_) : value(value_) {}
        s32 value;
    };

    bool _0 = false;
    Type mType{0};
};
KSYS_CHECK_SIZE_NX150(DieInfo, 0x8);

}  // namespace uking::act
