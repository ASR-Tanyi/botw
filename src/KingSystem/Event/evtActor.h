#pragma once

#include <container/seadPtrArray.h>
#include <math/seadMatrix.h>
#include <prim/seadBitFlag.h>
#include <prim/seadEnum.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace evfl {
struct ResAction;
struct ResActor;
struct ResQuery;
}  // namespace evfl

namespace ksys::act {
class Actor;
}

namespace ksys::map {
class Object;
}

namespace ksys::evt {

class ActionBase;
class ActorBinding;
class ActorManager;
class EventFlow;
class Query;

/// An actor that takes part in an event.
// TODO: incomplete
class ActorBase {
    SEAD_RTTI_BASE(ActorBase)
public:
    // FIXME: figure out what the states are.
    SEAD_ENUM(State, _0, _1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16,
              _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27)

    struct FindResult {
        act::Actor* actor = nullptr;
        s32 status = 1;
    };

    ActorBase(ActorBinding* binding, ActorManager* manager, sead::Heap* heap);
    virtual ~ActorBase();

    /// @return whether the actor exists or does not need to be created.
    virtual bool create();
    virtual bool m5(bool a1, bool a2);
    virtual bool m6();
    virtual void m7(bool a1, bool a2);
    virtual void m8();
    virtual void calc();
    virtual void m10() = 0;
    virtual void findActor(FindResult* result);
    virtual void m12();

    // 0x0000007100da82c0
    void init(ActorBinding* binding, EventFlow* flow);

    ActionBase* getAction(const evfl::ResAction* action) const;
    Query* getQuery(const evfl::ResQuery* query) const;
    bool isCreated() const;
    bool isState26() const { return mState == State::_26; }
    bool isState6() const { return s32(State(mState)) == State::_6; }
    bool isState27() const { return s32(State(mState)) == State::_27; }
    /// Whether the actor could not be created or is not needed anymore.
    bool isInvalid() const {
        return mState == State::_24 || mState == State::_25 || mState == State::_26;
    }
    void sleep();
    /// @return whether all actions are finished.
    bool areActionsFinished() const;
    void resetActionContexts();
    void sub_7100DAB470();

    act::BaseProcLink& getLink() { return mLink; }
    const act::BaseProcLink& getLink() const { return mLink; }
    const sead::SafeString& getName() const { return mName; }
    const sead::SafeString& getSubName() const { return mSubName; }
    State getState() const { return mState; }
    ActorManager* getManager() const { return mManager; }
    const char* get1b8() const { return _1b8; }
    const char* get1c0() const { return _1c0; }
    const sead::PtrArray<ActionBase>& getActions() const { return mActions; }
    void set1b2(bool value) { _1b2 = value; }

private:
    act::BaseProcLink mLink;
    act::BaseProcHandle mHandle;
    sead::FixedSafeString<64> mName;
    sead::FixedSafeString<64> mSubName;
    State mState = State::_0;
    sead::Heap* mHeap;
    sead::PtrArray<ActionBase> mActions;
    sead::PtrArray<Query> mQueries;
    const evfl::ResActor* mRes;
    ActorManager* mManager;
    sead::Matrix34f _118;
    sead::Matrix34f _148;
    sead::Matrix34f _178;
    map::Object* mMapObject = nullptr;
    bool _1b0 = false;
    bool _1b1 = false;
    bool _1b2 = false;
    bool _1b3 = false;
    bool _1b4 = false;
    const char* _1b8 = nullptr;
    const char* _1c0 = nullptr;
    sead::BitFlag32 mFlags;
};

}  // namespace ksys::evt
