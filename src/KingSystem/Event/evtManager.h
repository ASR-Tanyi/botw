#pragma once

#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
class BaseProcLink;
}

namespace ksys::evt {

class Context;
class Event;
class Metadata;

// TODO: incomplete
class EventFlowMgr {
public:
    // 0x0000007100dbf5dc
    void* findFreeStruct3A(act::Actor* actor);
};

// TODO
class Manager {
    SEAD_SINGLETON_DISPOSER(Manager)
    Manager();
    virtual ~Manager();

public:
    struct CallArg {
        u8 _0[0x30];
        bool _30 = false;
        bool _31 = false;
        bool _32 = false;
        bool _33 = false;
        const Metadata* metadata = nullptr;
        void* _40 = nullptr;
        act::Actor* actor = nullptr;
    };
    KSYS_CHECK_SIZE_NX150(CallArg, 0x50);

    void init(sead::Heap* heap);

    Event* getActiveEvent() const;
    bool hasActiveEvent() const;
    /// Finds an actor that takes part in the current event.
    /// @return nullptr if there is no such actor
    // 0x0000007100db2278
    act::BaseProcLink* getBaseProcLinkFromActiveEvent(const sead::SafeString& actor_name,
                                                      const sead::SafeString& unique_name);

    /// Returns the link that is used for an actor in an event, or the link of the active event.
    // 0x0000007100db12d8
    act::BaseProcLink* getBaseProcLinkForActorOrActiveLink(act::Actor* actor);
    /// @param entry_point Ignored if it is empty.
    // 0x0000007100db2910
    bool isActiveEvent(const sead::SafeString& name, const sead::SafeString& entry_point) const;

    sead::Heap* getEventHeap() const { return mEventHeap; }

    bool callEvent(const Metadata& metadata, act::Actor* actor = nullptr, void* x = nullptr);
    bool callEvent(CallArg* arg);

    void setNoDeleteCurrentActor(bool no_delete);

    Context* getActiveContext() const { return mActiveContext; }
    const sead::BitFlag32& getFlags1d2f4() const { return _1d2f4; }
    sead::BitFlag32& getFlags1d2f4() { return _1d2f4; }
    s32 get1d2f8() const { return _1d2f8; }
    EventFlowMgr* getEventFlowMgr() const { return mEventFlowMgr; }

    // 0x0000007100db2b1c
    bool someWeirdHardcodedCheck_KorokOrGanonOrBowling(act::Actor* actor);

private:
    u8 pad_20[0x1d178 - 0x20];
    sead::Heap* mEventHeap;
    u8 pad_1d188[0x1d1b8 - 0x1d188];
    sead::SafeArray<Context*, 32> mContexts;
    Context* mActiveContext;
    u8 pad_1d2c0[0x1d2e0 - 0x1d2c0];
    EventFlowMgr* mEventFlowMgr;
    u8 pad_1d2e8[0x1d2f4 - 0x1d2e8];
    sead::BitFlag32 _1d2f4;
    s32 _1d2f8;
};

}  // namespace ksys::evt
