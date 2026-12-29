#pragma once

#include <basis/seadTypes.h>
#include <container/seadObjList.h>
#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Event/evtBaseProcLinkForEvent.h"
#include "KingSystem/Event/evtCallArg.h"
#include "KingSystem/Event/evtEventFlowMgr.h"
#include "KingSystem/Utils/Thread/ActorMessageTransceiver.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
class BaseProcLink;
}  // namespace ksys::act

namespace ksys::evt {

class Context;
class Event;
class EventPatroller;
class IGameEventSystem;
class TimelineClipTable;
class EventSysActors;
class Metadata;

/// The types of the messages that can be sent to the event manager.
class ManagerMessageType {
public:
    enum ValueType {
        /// Starts the event that is described by a BaseProcLinkForEvent.
        CallEvent = 0x800002,
    };

    ManagerMessageType() : mValue(CallEvent) {}
    ManagerMessageType(ValueType value) : mValue(value) {}
    operator int() const volatile { return mValue; }

private:
    s32 mValue;
};

class IManager {
public:
    virtual ~IManager() = default;
};

// TODO: incomplete
class Manager : public IManager, public ActorMessageTransceiver::IHandler {
    SEAD_SINGLETON_DISPOSER(Manager)
    Manager();
    ~Manager() override;

public:
    void init(sead::Heap* heap);

    void initBeforeStageGen();
    void initBeforeStageGenB();
    void residentMgrFinish();
    void clearAllPendingEvents();
    void preCalc();

    /// @param actor  The actor that starts the event
    bool callEvent(const Metadata& metadata, act::Actor* actor = nullptr, void* x = nullptr);
    bool callEvent(CallArg* arg);
    /// Whether the event can be started while the player is in the air.
    bool isEventStartableAir(const BaseProcLinkForEvent& link) const;
    bool isEventStartableAir2(const BaseProcLinkForEvent& link) const;

    bool sendMessage(const MesTransceiverId& dest, MessageType type, void* user_data);
    const MesTransceiverId& getMessageTransceiverId() const { return *mMessageTransceiver.getId(); }

    Event* getActiveEvent() const;
    Event* getActiveEvent2() const;
    bool hasActiveEvent() const;
    bool isActiveEventTypeEquals1() const;
    /// @return whether there is an active event
    bool getActiveEventName(const char** event_name, const char** entry_point) const;
    const char* getActiveEventName() const;
    bool getActiveEventEntryPointName(sead::BufferedSafeString* name) const;
    /// @param entry_point Ignored if it is empty.
    bool isActiveEvent(const sead::SafeString& name, const sead::SafeString& entry_point) const;
    bool isActiveEvent(const BaseProcLinkForEvent& link) const;
    bool isActiveEventExact(const sead::SafeString& name,
                            const sead::SafeString& entry_point) const;
    bool checkEventCancel() const;
    bool isActiveEventCancelled() const;

    /// Finds an actor that takes part in the current event.
    /// @return nullptr if there is no such actor
    act::BaseProcLink* getBaseProcLinkFromActiveEvent(const sead::SafeString& actor_name,
                                                      const sead::SafeString& unique_name);
    /// Returns the actor that is called "Argument" or "Current" in the active event.
    act::BaseProcLink* getArgumentActorLink();
    /// Returns the link that is used for an actor in an event, or the link of the active event.
    act::BaseProcLink* getBaseProcLinkForActorOrActiveLink(act::Actor* actor);
    /// Returns the actor that has started the event of an actor, or the active event.
    act::Actor* getStarterActor(act::Actor* actor);
    void setNoDeleteCurrentActor(bool no_delete);
    void setActorBeingDeletedOnContexts(act::Actor* actor);

    void incrementAliveEventFlowCount();
    void decrementAliveEventFlowCount();
    bool isNoEventFlowAlive() const;

    bool finishedLoadingResidentData();
    bool eventResidentMgrFinished();
    bool loadAllEventResources(bool x);
    void sub_7100DB2884();
    void unloadSceneChangeEventFlows();
    void setFlags1000();

    // 0x0000007100db2b1c
    bool someWeirdHardcodedCheck_KorokOrGanonOrBowling(act::Actor* actor);

    sead::Heap* getEventHeap() const { return mEventHeap; }
    Context* getActiveContext() const { return mActiveContext; }
    const sead::BitFlag32& getFlags1d2f4() const { return _1d2f4; }
    TimelineClipTable* getTimelineClipTable() const { return mTimelineClipTable; }
    EventSysActors* getSysActors() const { return mSysActors; }
    IGameEventSystem* getGameEventSystem() const { return mGameEventSystem; }
    sead::BitFlag32& getFlags1d2f4() { return _1d2f4; }
    s32 get1d2f8() const { return mNumFramesWithoutEvent; }
    EventFlowMgr* getEventFlowMgr() const { return mEventFlowMgr; }

private:
    struct CameraOffset {
        virtual ~CameraOffset() = default;

        sead::Vector3f pos = sead::Vector3f::zero;
        bool _14 = false;
        s32 _18 = 0;
        sead::Vector3f at = sead::Vector3f::zero;
    };

    // TODO: figure out what this is. Probably related to the player.
    struct Unk1 {
        virtual ~Unk1();
        virtual void m2();
        virtual void m3();
        virtual void m4();
        virtual void m5();
        virtual void m6();
        virtual void m7();
        virtual void m8();
        virtual void m9();
        virtual void m10();
        virtual void m11();
        virtual void m12();
        virtual void m13();
        virtual void m14();
        virtual void m15();
        virtual void m16();
        virtual void m17();
        virtual void m18();
        virtual void m19();
        virtual void m20();
        /// @return whether events that cannot be started in the air can be started
        virtual bool m21();
    };

    static constexpr s32 cNumContexts = 32;
    static constexpr s32 cNumPendingEvents = 256;

    // 0x0000007100db07c4
    bool doCallEvent(const CallArg* arg, s32* priority);

    inline void clearPendingEvents();

    void handleAck(const MessageAck& ack) override;
    int handleMessage(const Message* message) override;

    ActorMessageTransceiver mMessageTransceiver;
    mutable sead::CriticalSection mPendingEventsCS;
    sead::FixedObjList<BaseProcLinkForEvent, cNumPendingEvents> mPendingEvents;
    void* _1d100 = nullptr;
    Unk1* _1d108 = nullptr;
    void* _1d110 = nullptr;
    bool _1d118 = false;
    EventPatroller* mPatroller = nullptr;
    u8 _1d128[4]{};
    bool _1d12c = false;
    sead::CriticalSection _1d130;
    s32 mNumAliveEventFlows = 0;
    s32 _1d174 = 0;
    bool _1d178 = false;
    sead::Heap* mEventHeap = nullptr;
    CameraOffset mCameraOffset;
    sead::BitFlag32 _1d1b0;
    sead::SafeArray<Context*, cNumContexts> mContexts;
    Context* mActiveContext;
    Context* mPreviousContextMaybe;
    IGameEventSystem* mGameEventSystem = nullptr;
    TimelineClipTable* mTimelineClipTable;
    void* _1d2d8;
    EventFlowMgr* mEventFlowMgr;
    void* _1d2e8 = nullptr;
    s32 _1d2f0 = 0;
    sead::BitFlag32 _1d2f4;
    s32 mNumFramesWithoutEvent = 999;
    sead::FixedSafeString<96> _1d300;
    EventSysActors* mSysActors;
    sead::FixedSafeString<64> _1d380;
    s32 _1d3d8;
    EventFlow* _1d3e0;
    EventFlow* _1d3e8;
    sead::Vector3f _1d3f0;
    sead::FixedSafeString<32> _1d400;
};
KSYS_CHECK_SIZE_NX150(Manager, 0x1d438);

}  // namespace ksys::evt
