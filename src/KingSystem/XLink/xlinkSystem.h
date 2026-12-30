#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <math/seadMatrix.h>

namespace ksys::xlink {

// TODO: incomplete
class System {
    SEAD_SINGLETON_DISPOSER(System)
    System();
    ~System();

public:
    // 0x0000007101240634
    void sub_7101240634(void* a1, const sead::Matrix34f& mtx, bool a3);
};

}  // namespace ksys::xlink
