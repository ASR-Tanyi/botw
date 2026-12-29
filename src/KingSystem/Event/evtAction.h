#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <evfl/Action.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace evfl {
struct ActionArg;
struct ResAction;
}  // namespace evfl

namespace ksys::act {
class Actor;
}

namespace ksys::evt {

class ActionContext;
class ActorBase;

/// Performs an action of an event actor. An action can be performed several times in parallel.
// TODO: incomplete
class ActionBase {
    SEAD_RTTI_BASE(ActionBase)
public:
    struct Instance {
        evfl::ActionDoneHandler handler;
        ActionContext* context;
    };
    KSYS_CHECK_SIZE_NX150(Instance, 0x38);

    ActionBase(const evfl::ResAction* action, ActorBase* actor);
    virtual ~ActionBase();

    virtual void start(Instance* instance, const evfl::ActionArg& arg,
                       evfl::ActionDoneHandler&& handler);
    virtual void m5(ActionContext* context, const evfl::ActionArg& arg);
    virtual void startOneShot(ActionContext* context, const evfl::ActionArg& arg);
    virtual void m7() {}
    virtual void calc();

    void handle(const evfl::ActionArg& arg, evfl::ActionDoneHandler&& handler);
    void finishAll();
    void finish(Instance* instance);

    /// @param actor  The actor that was performing the action (optional)
    void cancel(act::Actor* actor);
    /// @return whether no action is being performed.
    bool isFinished() const;
    void sub_7100DA7C8C();
    void resetContexts();

    const evfl::ResAction* getRes() const { return mRes; }
    sead::SafeArray<Instance, 32>& getInstances() { return mInstances; }
    const sead::SafeArray<Instance, 32>& getInstances() const { return mInstances; }

private:
    ActorBase* mActor;
    sead::SafeArray<Instance, 32> mInstances;
    const evfl::ResAction* mRes;
    s32 _718 = 0;
};
KSYS_CHECK_SIZE_NX150(ActionBase, 0x720);

}  // namespace ksys::evt
