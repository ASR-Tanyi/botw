#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <evfl/Action.h>
#include <evfl/Param.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadEnum.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>
#include "KingSystem/Event/evtTimelineClipTable.h"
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
    virtual void m11() = 0;
};

// TODO: incomplete
class Event {
public:
    enum class Flag : u64 {
        _1 = 1,
        _2 = 2,
        _4 = 4,
        _8 = 8,
        _10 = 0x10,
        _20 = 0x20,
        _40 = 0x40,
        _80 = 0x80,
        /// Whether the event is counted by the event manager.
        CountedAsAlive = 0x100,
        _200 = 0x200,
        _400 = 0x400,
        _1000 = 0x1000,
        _2000 = 0x2000,
        ExistFadeIn = 0x10000,
        ExistFlagControl = 0x20000,
        AutoSave = 0x40000,
        _80000 = 0x80000,
        _100000 = 0x100000,
        ExistGimmickReset = 0x200000,
        ExistEnableCameraInput = 0x400000,
        ExistDisableCameraInput = 0x800000,
        PauseNonDemoMember = 0x1000000,
        HideNonDemoMember = 0x2000000,
        HideNonDemoMemberCharacter = 0x4000000,
        BlackFadeIn = 0x8000000,
        BlackFadeOut = 0x10000000,
        DisableUnequip = 0x20000000,
        DisableUnlift = 0x40000000,
        DisableGetOffSunazarashi = 0x80000000,
        EnableSquat = 0x100000000,
        DemoEvent = 0x200000000,
        Async = 0x800000000,
        _1000000000 = 0x1000000000,
        _2000000000 = 0x2000000000,
        _10000000000 = 0x10000000000,
        _20000000000 = 0x20000000000,
        _40000000000 = 0x40000000000,
        HasMovie = 0x80000000000,
        DisableEventStartInterval = 0x100000000000,
        NotFoundMovie = 0x200000000000,
        _400000000000 = 0x400000000000,
        _800000000000 = 0x800000000000,
        _1000000000000 = 0x1000000000000,
        VanishMotorcycle = 0x2000000000000,
        ClothCenteredAtLocation = 0x4000000000000,
    };

    SEAD_ENUM(Type, FullPackage, Load, Seamless, Async)

    /// Information about the cameras, the player and an actor at the start and at the end of an
    /// event.
    struct Transition {
        sead::Vector3f init_camera_pos;
        sead::Vector3f init_camera_at;
        f32 init_camera_fov;
        sead::Vector3f last_camera_pos;
        sead::Vector3f last_camera_at;
        sead::Vector3f last_player_pos;
        sead::Vector3f last_player_dir;
        f32 last_camera_fov;
        const char* special_actor_name;
        sead::Vector3f last_special_actor_pos;
        sead::Vector3f last_special_actor_dir;
        /// Whether at least one of the values has been specified.
        bool is_specified;
    };
    KSYS_CHECK_SIZE_NX150(Transition, 0x78);

    struct InitArg {
        sead::Heap* heap;
        Context* context;
        const char* event_name;
        const char* entry_point_name;
        Type type;
        /// Used instead of the mode in the event info unless this is 4.
        s32 forced_type;
        const char* movie;
        const al::ByamlIter* info;
        bool text_only_movie;
        bool exist_fade_in;
        bool exist_flag_control;
        bool auto_save;
        bool exist_gimmick_reset;
        bool exist_enable_camera_input;
        bool exist_disable_camera_input;
        bool disable_unequip;
        bool disable_unlift;
        bool disable_get_off_sunazarashi;
        bool disable_event_start_interval;
        bool enable_squat;
        bool pause_non_demo_member;
        bool hide_non_demo_member;
        bool hide_non_demo_member_character;
        const char* next_event;
        bool _50;
        bool demo_event;
        bool async;
        bool has_movie;
        bool not_found_movie;
        u8 fade_in_color;
        u8 fade_out_color;
        Transition transition;
        s32 wait_frame;
        bool vanish_motorcycle;
        bool cloth_centered_at_location;
    };
    KSYS_CHECK_SIZE_NX150(InitArg, 0xd8);

    explicit Event(const InitArg& arg);
    virtual ~Event();

    SEAD_RTTI_BASE(Event)

public:
    virtual void m4() {}
    virtual f32 getFrameCount() const = 0;
    virtual s32 getType() const = 0;
    virtual TimelineClipTable::Timeline* getClipTableTimeline() { return nullptr; }
    virtual void m8(s32 command) {}
    virtual void printStatus(sead::BufferedSafeString* status);
    virtual bool m10(const evfl::ActionArg& arg) { return false; }
    virtual void init_() = 0;
    virtual void calc_() = 0;
    virtual void start_() = 0;
    virtual bool isFinished_() = 0;
    virtual void createResource() = 0;
    virtual void m16() = 0;
    virtual void m17() = 0;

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
    bool isPauseNonDemoMember() const;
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

protected:
    sead::Heap* mHeap;
    sead::FixedSafeString<64> mEventName;
    sead::FixedSafeString<128> mEntryPointName;
    IEventHandler* mHandler;
    EventResource* mResource;
    ActorManager* mActorManager;
    Context* mContext;
    char* mMetadataBuffer;
    evfl::MetaDataPack mMetaDataPack;
    sead::SafeArray<evfl::ActionDoneHandler, 3> mDoneHandlers;
    sead::Matrix34f mMtx;
    Type mType{};
    f32 mFrameRate;
    EventFlow* mEventFlow;
    sead::FixedSafeString<32> mNextEvent;
    Transition mTransition;
    s32 mNumFrames;
    al::ByamlIter mInfo;
    s32 mWaitFrame;
    res::Handle mExtraModelRes;
    s32 mId;
    sead::TypedBitFlag<Flag> mFlags;
    /// Names of the actors that are hidden during the event.
    sead::SafeArray<sead::FixedSafeString<64>, 8> mVisibleOffActors;
    s32 mNumVisibleOffActors;
    sead::Vector2f _60c;
    sead::Vector2f _614;
};
KSYS_CHECK_SIZE_NX150(Event, 0x620);

}  // namespace ksys::evt
