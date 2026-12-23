#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace ksys::res {
class AIProgram;
}

namespace ksys::act::ai {

class Behavior {
    SEAD_RTTI_BASE(Behavior)

public:
    struct InitArg {
        Actor* actor;
        /// The index of the behavior definition in the actor's AI program.
        s32 def_idx;
    };
    KSYS_CHECK_SIZE_NX150(InitArg, 0x10);

    explicit Behavior(const InitArg& arg);
    virtual ~Behavior() = default;

    bool init(sead::Heap* heap);

    s32 getCalcTiming() const;
    bool isNoStop() const;

    /// Adds this behavior to the active list. Returns false if it was already active.
    bool activate(Behavior** active_list, Behavior** pending_list);
    /// Removes this behavior from the active list once nothing else needs it.
    /// Returns false if it is still active.
    bool deactivate(Behavior** active_list, Behavior** pending_list);
    /// Calls leave() if a leave is pending. Returns the next behavior in the pending list.
    Behavior* processPendingLeave();
    /// Calls enter() if an enter is pending. Returns the next behavior in the pending list.
    Behavior* processPendingEnter();

    virtual bool hasPreDeleteCb() { return false; }
    virtual bool hasUpdateForPreDeleteCb() { return false; }
    virtual bool init_(sead::Heap*) { return true; }
    virtual void calc() {}
    virtual void enter() {}
    virtual void leave() {}
    virtual void loadParams() {}
    virtual void onChangeChild() {}
    virtual bool updateForPreDelete() { return true; }
    virtual void onPreDelete() {}

protected:
    enum class PendingState : u8 {
        None = 0,
        Enter = 1,
        Leave = 2,
        Cancelled = 3,
    };

    res::AIProgram* getAIProg() const;
    void updatePendingState(Behavior** pending_list);

    Actor* mActor{};
    s16 mDefIdx{};
    u8 mActiveCount{};
    PendingState mPendingState{};
    Behavior* mNextActive{};
    Behavior* mNextPending{};
};
KSYS_CHECK_SIZE_NX150(Behavior, 0x28);

struct BehaviorFactory {
    using CreateFn = Behavior* (*)(const Behavior::InitArg& arg, sead::Heap* heap);
    u32 hash;
    CreateFn create_fn;
};

class Behaviors {
public:
    Behaviors();
    ~Behaviors();

    void finalize();

    bool init(Actor* actor, sead::Heap* heap);
    bool updateForPreDelete() const;
    void onPreDelete() const;

    const sead::Buffer<Behavior*>& getClasses() const { return mClasses; }

    static BehaviorFactory* getFactory(const sead::SafeString& name);
    static void setFactories(int count, BehaviorFactory* factories);

private:
    static inline sead::Buffer<BehaviorFactory> sFactories;
    sead::Buffer<Behavior*> mClasses;
    // Non-owning buffer.
    sead::Buffer<Behavior*> mOnPreDeleteCbs;
    // Non-owning buffer.
    sead::Buffer<Behavior*> mUpdateForPreDeleteCbs;
};

}  // namespace ksys::act::ai
