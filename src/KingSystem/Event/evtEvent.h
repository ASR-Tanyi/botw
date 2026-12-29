#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <evfl/Param.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadEnum.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace evfl {
struct ActionArg;
}

namespace ksys::evt {

class ActorManager;
class BaseProcLinkForEvent;
class Context;
class Event;
class EventFlow;
class EventResource;

/// Used to notify the game about the state of an event.
class IEventHandler {
    SEAD_RTTI_BASE(IEventHandler)
public:
    virtual ~IEventHandler();
    virtual void m4() = 0;
    virtual bool calc() = 0;
    virtual void updateStatus() = 0;
    virtual const char* getStatus() = 0;
    virtual void init(evfl::MetaDataPack* pack, BaseProcLinkForEvent* link) = 0;
    virtual void onNextEvent(Event* event) = 0;
    virtual bool isPlaying() = 0;
};

// TODO: incomplete
class Event {
public:
    enum class Flag : u64 {
        _1 = 1,
        _2 = 2,
        _4 = 4,
        _8 = 8,
        _20 = 0x20,
        _40 = 0x40,
        _80 = 0x80,
        /// Whether the event is counted by the event manager.
        CountedAsAlive = 0x100,
        _1000 = 0x1000,
        _2000 = 0x2000,
        _80000 = 0x80000,
        _1000000 = 0x1000000,
        /// Whether to hide actors during the event.
        _2000000 = 0x2000000,
        _100000000 = 0x100000000,
        _200000000 = 0x200000000,
        _1000000000 = 0x1000000000,
        _2000000000 = 0x2000000000,
        _20000000000 = 0x20000000000,
        _40000000000 = 0x40000000000,
        _80000000000 = 0x80000000000,
        _400000000000 = 0x400000000000,
        _800000000000 = 0x800000000000,
        _1000000000000 = 0x1000000000000,
    };

    SEAD_ENUM(Type, _0, _1, _2, _3)

    Event();
    virtual ~Event();

    SEAD_RTTI_BASE(Event)

public:
    virtual void m4() {}
    virtual f32 getFrameCount() const = 0;
    virtual s32 getType() const = 0;
    virtual void* m7() { return nullptr; }
    virtual void m8() {}
    virtual void printStatus(sead::BufferedSafeString* status);
    virtual bool m10(const evfl::ActionArg& arg) { return false; }
    virtual void m11() = 0;
    virtual void m12() = 0;
    virtual void m13() = 0;
    virtual void m14() = 0;
    virtual void createResource() = 0;

    bool isEventTypeNotMovieWithNoPath() const;
    void createResourceAndActorManager(bool x);
    void acquireEventFlow();
    /// @return 0 if the resources are still being loaded, 2 if they could not be loaded, 1
    /// otherwise.
    s32 updateResourceLoad();
    void init();
    /// Deletes the actors and the resources.
    /// @return whether they have been deleted.
    bool finalize(bool x, bool y);
    void start();
    /// Hides the actors that should not be visible during the event.
    void hideActors();
    void showHiddenActors();
    // 0x0000007100db6294
    void initNoPauseActors();

    bool hasFlag(Flag flag) const { return mFlags.isOn(flag); }
    bool isFlag2000Set() const { return mFlags.isOn(Flag::_2000); }
    bool isCancelledMaybe() const { return hasFlag(Flag::_800000000000); }

    const sead::SafeString& getEventName() const { return mEventName; }
    const sead::SafeString& getEntryPointName() const { return mEntryPointName; }
    EventResource* getResource() const { return mResource; }
    const sead::Matrix34f& getMtx() const { return mMtx; }
    ActorManager* getActorManager() const { return mActorManager; }

    /// Returns the information that was used to start the event.
    BaseProcLinkForEvent* getBaseProcLink() const;
    bool isFlag1000000Set() const;
    bool sub_7100DB6C64() const;
    bool sub_7100DB8B04() const;
    /// Updates the event.
    /// @return whether the event is finished.
    bool calc();
    void updateStatus();
    const char* getStatus();
    void setupActors();
    void initActors();
    void setFlag4();
    void setFlag1000000000() { mFlags.set(Flag::_1000000000); }
    void onNextEvent(Event* next);
    bool isPlaying();
    void sub_7100DB8AB4();
    void sub_7100DB8ABC();
    void exit();
    void cancel(bool x);
    bool loadResource(bool x);
    // 0x0000007100db7a1c
    bool shouldHideActor(act::Actor* actor);

    /// The event that is currently being updated.
    static Event* sCurrentEvent;

private:
    sead::Heap* mHeap;
    sead::FixedSafeString<64> mEventName;
    sead::FixedSafeString<128> mEntryPointName;
    IEventHandler* mHandler;
    EventResource* mResource;
    ActorManager* mActorManager;
    Context* mContext;
    char* mMetadataBuffer;
    evfl::MetaDataPack mMetaDataPack;
    u8 _148[0x1d8 - 0x148];
    sead::Matrix34f mMtx;
    Type mType;
    EventFlow* mEventFlow;
    sead::FixedSafeString<32> _218;
    u8 _250[0x2c8 - 0x250];
    s32 mNumFrames;
    al::ByamlIter _2d0;
    u8 _2e0[0x2e8 - 0x2e0];
    res::Handle mExtraModelRes;
    s32 mId;
    sead::TypedBitFlag<Flag> mFlags;
    /// Names of the actors that are hidden during the event.
    sead::SafeArray<sead::FixedSafeString<64>, 8> mVisibleOffActors;
    s32 mNumVisibleOffActors;
    sead::Vector2f _60c;
    sead::Vector2f _614;
};
// sizeof() = 0x620

}  // namespace ksys::evt
