#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace ksys::evt {

class Metadata;

struct CallArg {
    /// Only used if has_mtx is set.
    sead::Matrix34f mtx;
    bool has_mtx = false;
    bool _31 = false;
    bool _32 = false;
    bool _33 = false;
    const Metadata* metadata = nullptr;
    void* _40 = nullptr;
    act::Actor* actor = nullptr;
};
KSYS_CHECK_SIZE_NX150(CallArg, 0x50);

}  // namespace ksys::evt
