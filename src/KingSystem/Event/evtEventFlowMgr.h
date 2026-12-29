#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace ksys::evt {

class EventFlow;

// TODO: incomplete
class EventFlowMgr {
public:
    EventFlowMgr();
    virtual ~EventFlowMgr();

    struct Struct3A {
        void assignToActor(act::Actor* actor);

        void* _0;
        void* _8;
        bool mIsUsed;
    };
    KSYS_CHECK_SIZE_NX150(Struct3A, 0x18);

    // 0x0000007100dbe73c
    void calc(bool x);

    /// Loads an event so that it can be started immediately.
    /// @return nullptr if the event could not be loaded.
    EventFlow* load(const sead::SafeString& event_name, const sead::SafeString& entry_point);
    // 0x0000007100dbeb5c
    EventFlow* load(const sead::SafeString& event_name, const sead::SafeString& entry_point,
                    bool a3, bool a4, void* a5);
    void unload(EventFlow* flow);
    // 0x0000007100dbf080
    EventFlow* acquireEventFlow(const sead::SafeString& event_name,
                                const sead::SafeString& entry_point);

    bool areAllEventFlowsReady() const;
    bool loadEventResourceForAllEventFlows(bool x);
    // 0x0000007100dbf50c
    bool sub_7100DBF50C();
    // 0x0000007100dbf2b4
    void sub_7100DBF2B4(bool x);

    // 0x0000007100dbf5dc
    Struct3A* findFreeStruct3A(act::Actor* actor);

private:
    sead::Buffer<EventFlow> mEventFlows;
    u8 _18[0x28 - 0x18];
    sead::Buffer<Struct3A> _28;
    sead::Buffer<Struct3A> _38;
    u8 _48[0x78 - 0x48];
    sead::CriticalSection mCS;
};

}  // namespace ksys::evt
