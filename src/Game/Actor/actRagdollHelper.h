#pragma once

#include <basis/seadTypes.h>
#include <heap/seadHeap.h>
#include <math/seadBoundBox.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// Information about the damage that causes a ragdoll reaction.
struct RagdollDamageInfo {
    explicit RagdollDamageInfo(bool is_partial_) : is_partial(is_partial_) {}

    sead::Matrix34f source_mtx = sead::Matrix34f::ident;
    s32 min_dmg = -1;
    s32 damage_type = -1;
    s32 dir_type = -1;
    s32 _3c = 0;
    sead::Vector3f impulse = sead::Vector3f::zero;
    sead::Vector3f pos = sead::Vector3f::zero;
    f32 _58 = 1.0f;
    bool _5c = false;
    bool is_attacker_source = false;
    bool is_in_air = false;
    bool _5f = false;
    bool _60 = false;
    bool _61 = false;
    bool _62 = false;
    bool is_partial;
};
KSYS_CHECK_SIZE_NX150(RagdollDamageInfo, 0x64);

/// Controls the ragdoll of an actor.
// TODO: incomplete
class RagdollHelper {
public:
    explicit RagdollHelper(ksys::act::Actor* actor) : mActor(actor) {}

    // 0x00000071006ecc78
    bool init(sead::Heap* heap);
    // 0x00000071006ecd08
    void finalize();
    // 0x00000071006ecf0c
    void setupBodies();
    // 0x00000071006ed100
    void startBlowFromDamage(const RagdollDamageInfo& info);
    // 0x00000071006ed54c
    void startPartialFromDamage(const RagdollDamageInfo& info);
    // 0x00000071006eda58
    bool removeFromWorldAndResetLinks();
    // 0x00000071006eda80
    void calcBlend();
    // 0x00000071006edcb8
    void end();
    // 0x00000071006edd5c
    void start();
    // 0x00000071006eddd4
    bool isFullyActiveWithImpulseHelper() const;
    // 0x00000071006ee128
    void getImpulseValuesMaybe(sead::Vector3f* values) const;
    // 0x00000071006ee148
    f32 getImpulseTimeSecMaybe() const;

    bool hasImpulseHelper() const { return mImpulseHelper != nullptr; }

private:
    /* 0x00 */ ksys::act::Actor* mActor;
    /* 0x08 */ void* mImpulseHelper = nullptr;
    /* 0x10 */ u8 _10[0x88 - 0x10];
    /* 0x88 */ f32 _88 = 10.0f;
    /* 0x8c */ f32 _8c = 0.0f;
    /* 0x90 */ f32 _90 = 0.0f;
    /* 0x94 */ f32 _94 = 1.0f;
    /* 0x98 */ f32 _98 = 10.0f;
    /* 0x9c */ bool _9c = false;
    /* 0xa0 */ sead::BoundBox3f _a0;
    /* 0xb8 */ s32 _b8 = 0;
    /* 0xbc */ s32 _bc = 4;
    /* 0xc0 */ s32 _c0 = -1;
    /* 0xc4 */ s32 _c4 = 0;
    /* 0xc8 */ s32 _c8 = -1;
    /* 0xcc */ s32 _cc = -1;
    /* 0xd0 */ bool _d0 = false;
    /* 0xd1 */ bool _d1 = false;
    /* 0xd2 */ sead::BitFlag8 _d2;
};
KSYS_CHECK_SIZE_NX150(RagdollHelper, 0xd8);

}  // namespace uking::act
