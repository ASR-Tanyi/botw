#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <thread/seadAtomic.h>
#include <thread/seadCriticalSection.h>

namespace ksys::phys {

/// Moves an actor along a path on the nav mesh.
// TODO: incomplete
class NavMeshCharacter {
public:
    // 0x0000007100f76260
    void sub_7100F76260(const sead::Vector3f& velocity);
    // 0x0000007100f76314
    void sub_7100F76314();
    // 0x0000007100f76778
    void stopMaybe();
    // 0x0000007100f76790
    void resumeMaybe();

    const sead::Vector3f& get248() const { return _248; }

private:
    u8 _0[0x1e0];
    /* 0x1e0 */ sead::CriticalSection mCS;
    /* 0x220 */ sead::Atomic<u32> mFlags;
    u8 _224[0x248 - 0x224];
    /* 0x248 */ sead::Vector3f _248;
};

}  // namespace ksys::phys
