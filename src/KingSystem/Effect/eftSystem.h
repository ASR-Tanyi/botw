#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <math/seadVector.h>

namespace ksys::eft {

// TODO: incomplete
class System {
    SEAD_SINGLETON_DISPOSER(System)
    System();

public:
    // 0x00000071011b8584
    void sub_71011B8584(bool x);
    // 0x00000071011b8658
    void sub_71011B8658(bool x);

    u8 _20[0x192cc - 0x20];
    // These are set to the direction and to the up vector of the Magnesis effect.
    /* 0x192cc */ sead::Vector3f _192cc;
    /* 0x192d8 */ sead::Vector3f _192d8;
};

}  // namespace ksys::eft
