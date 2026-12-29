#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <prim/seadSafeString.h>

namespace evfl {
struct ActionArg;
class ActionDoneHandler;
struct QueryArg;
}  // namespace evfl

namespace ksys::act {
class Actor;
}

namespace ksys::evt {

class EventFlow;
class Actor;
class EventResource;

// TODO: incomplete
class ActorManager {
public:
    virtual ~ActorManager();

    // 0x0000007100da2c18
    Actor* getActorByPointer(act::Actor* actor) const;
    // 0x0000007100da2c94
    Actor* getActorByName(const sead::SafeString& name, const sead::SafeString& unique_name) const;
    Actor* sub_7100DA2E84(act::Actor* actor) const;
    // 0x0000007100da2408
    void allocActors(void* flowchart, sead::Heap* heap, EventFlow* flow);
    // 0x0000007100da2618
    void sub_7100DA2618(void* flowchart);
    // 0x0000007100da2774
    bool sub_7100DA2774(bool x, bool y);
    // 0x0000007100da283c
    void callActorStuff();
    // 0x0000007100da34e8
    void sub_7100DA34E8();
    // 0x0000007100da3698
    void sub_7100DA3698();
    // 0x0000007100da375c
    void sub_7100DA375C();

    void setNoDeleteCurrentActor(bool no_delete) { mNoDeleteCurrentActor = no_delete; }
    void setResource(EventResource* resource) { mResource = resource; }

    static void actionHandler(const evfl::ActionArg& arg, evfl::ActionDoneHandler handler);
    static int queryHandler(const evfl::QueryArg& arg);

private:
    sead::PtrArray<Actor> mActors;
    u8 _18[0x28 - 0x18];
    EventResource* mResource;
    bool mNoDeleteCurrentActor;
    u8 _31[0x58 - 0x31];
};

}  // namespace ksys::evt
