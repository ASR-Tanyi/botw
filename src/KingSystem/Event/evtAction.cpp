#include "KingSystem/Event/evtAction.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Event/evtActionContext.h"
#include "KingSystem/Event/evtActor.h"
#include "KingSystem/Event/evtActorManager.h"
#include "KingSystem/Event/evtEvent.h"

namespace ksys::evt {

// NON_MATCHING: the last two bools of the handlers are initialized with a single store
ActionBase::ActionBase(const evfl::ResAction* action, ActorBase* actor)
    : mActor(actor), mRes(action) {
    for (s32 i = 0; i < mInstances.size(); ++i)
        mInstances.mBuffer[i].context = nullptr;
}

ActionBase::~ActionBase() = default;

void ActionBase::m5(ActionContext* context, const evfl::ActionArg& arg) {
    mActor->m12();
    context->setStatus1(arg);
    context->sendActionMessage(&mActor->getLink());
    _718 = 0;
}

void ActionBase::startOneShot(ActionContext* context, const evfl::ActionArg& arg) {
    context->setStatus1ForOneShot(arg);
    if (mActor->getManager()->getEvent()->m10(arg))
        context->setFlag8();
    context->sendOneShotActionMessage(&mActor->getLink());
}

ActionContext::ActionContext() {
    reset();
    _48 = 0;
    mType = Type::Query;
    _a58 = nullptr;
    _40 = 0;
    _44 = 0;
    _af0 = -1;
}

bool ActionBase::isFinished() const {
    for (s32 i = 0; i < mInstances.size(); ++i) {
        const auto* context = mInstances.mBuffer[i].context;
        if (context && !context->isFlag20Set() && !context->isInactive())
            return false;
    }
    return true;
}

void ActionBase::resetContexts() {
    for (auto& instance : mInstances.mBuffer) {
        if (!instance.context || instance.context->isFlag20Set())
            continue;
        instance.context->reset();
        instance.context = nullptr;
    }
}

}  // namespace ksys::evt
