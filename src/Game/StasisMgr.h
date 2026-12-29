#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <math/seadMatrix.h>

namespace ksys {
class Message;
}

namespace ksys::act {
class Actor;
}

namespace uking::act {
class StasisDamageRecords;
}

namespace uking {

/// Manages the Stasis rune.
// TODO: incomplete
class StasisMgr {
    SEAD_SINGLETON_DISPOSER(StasisMgr)
    StasisMgr();
    virtual ~StasisMgr();
    virtual void m2();
    virtual bool receiveMessage(const ksys::Message& message);

public:
    /// @return the index of the effect
    virtual s8 emitLockedTraceEffect(const sead::Matrix34f& mtx);

    // 0x0000007100681588
    /// @return nullptr if the actor isn't affected by Stasis
    act::StasisDamageRecords* getStasisDamageRecordByActor(ksys::act::Actor* actor);
    // 0x00000071006815f4
    /// Sets the pointer to null.
    void sub_71006815F4(act::StasisDamageRecords** records);
    // 0x00000071006815fc
    void emitLockedVectorEffectForRecord(ksys::act::Actor* actor,
                                         act::StasisDamageRecords* records);

    // 0x0000007100681b90
    static f32 getFlashColorMaxMaybe();
    // 0x0000007100681b98
    static s32 getFlashNumMaybe();
    // 0x0000007100681ba0
    static f32 getFlashRate();
};

}  // namespace uking
