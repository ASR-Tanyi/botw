#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace ksys::phys {

class ContactPointInfo;
class RagdollInstance;

/// Applies the impulses of an attack to a ragdoll.
// TODO: incomplete. The name is a guess
class RagdollImpulseHelper final {
public:
    struct Arg {
        /// The name of the impulse info in the ragdoll config list.
        sead::FixedSafeString<64> name{""};
        s32 level = 0;
        s32 _5c = -1;
        sead::Matrix34f actor_mtx = sead::Matrix34f::ident;
        sead::Matrix34f source_mtx = sead::Matrix34f::ident;
        sead::Vector3f impulse = sead::Vector3f::zero;
        f32 _cc = 1.0f;
        sead::Vector3f pos = sead::Vector3f::zero;
        bool _dc = false;
        bool is_blow = false;
        bool _de = false;
    };

    // 0x0000007100e9d810
    RagdollImpulseHelper();

    virtual void m0();

    // 0x0000007100e9d8b0
    bool init(act::Actor* actor, RagdollInstance* ragdoll, sead::Heap* heap);
    // 0x0000007100e9dac8
    void finalize();
    // 0x0000007100e9de68
    void setContactPointInfo(ContactPointInfo* info);
    // 0x0000007100e9de70
    void start(const Arg& arg);

    const sead::Vector3f& getC4() const { return _c4; }
    f32 getD4() const { return _d4; }
    bool getDC() const { return _dc; }
    void setDC(bool value) { _dc = value; }

private:
    u8 _8[0xc4 - 0x8];
    /* 0xc4 */ sead::Vector3f _c4;
    /* 0xd0 */ f32 _d0;
    /* 0xd4 */ f32 _d4;
    /* 0xd8 */ f32 _d8;
    /* 0xdc */ bool _dc;
    /* 0xe0 */ void* _e0;
};
KSYS_CHECK_SIZE_NX150(RagdollImpulseHelper, 0xe8);

}  // namespace ksys::phys
