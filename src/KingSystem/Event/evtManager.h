#pragma once

#include <heap/seadDisposer.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>

namespace ksys::act {
class Actor;
class BaseProcLink;
}

namespace ksys::evt {

class Event;
class Metadata;

// TODO
class Manager {
    SEAD_SINGLETON_DISPOSER(Manager)
    Manager();
    virtual ~Manager();

public:
    void init(sead::Heap* heap);

    Event* getActiveEvent() const;
    bool hasActiveEvent() const;
    /// Finds an actor that takes part in the current event.
    /// @return nullptr if there is no such actor
    // 0x0000007100db2278
    act::BaseProcLink* getBaseProcLinkFromActiveEvent(const sead::SafeString& actor_name,
                                                      const sead::SafeString& unique_name);

    sead::Heap* getEventHeap() const { return mEventHeap; }

    bool callEvent(const Metadata& metadata, act::Actor* actor = nullptr, void* x = nullptr);

    void setNoDeleteCurrentActor(bool no_delete);

    sead::BitFlag32& getFlags1d2f4() { return _1d2f4; }

private:
    u8 pad_20[0x1d178 - 0x20];
    sead::Heap* mEventHeap;
    u8 pad_1d188[0x1d2f4 - 0x1d188];
    sead::BitFlag32 _1d2f4;
};

}  // namespace ksys::evt
