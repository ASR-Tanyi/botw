#pragma once

#include <basis/seadTypes.h>

namespace gsys {

// TODO
class ModelRenderUnit {
public:
    void setSortPriorityMaybe(u32 priority) { _10 = (_10 & ~0x3c000000) | (priority << 26); }

protected:
    u8 _0[0x10];
    u32 _10;
};

}  // namespace gsys
