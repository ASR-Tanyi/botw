#include "KingSystem/Event/evtContext.h"
#include "KingSystem/Event/evtActor.h"
#include "KingSystem/Event/evtActorManager.h"
#include "KingSystem/Event/evtEvent.h"
#include "KingSystem/Event/evtEventFlowMgr.h"
#include "KingSystem/Event/evtManager.h"

namespace ksys::evt {

void Context::loadChildrenEvents() {
    if (!mChildEvents.isBufferReady())
        return;

    for (s32 idx = 0; idx < mChildEvents.size(); ++idx) {
        const s32 i = idx + 1;
        auto& child = mChildEvents[idx];
        if (child.flow)
            continue;

        if (getCurrentEventIdx() == i) {
            child._8 = true;
            continue;
        }

        if (child._8)
            continue;

        auto* event = mEvents.at(i);
        if (event->hasFlag(Event::Flag::_80000000000))
            continue;
        child.flow = Manager::instance()->getEventFlowMgr()->load(event->getEventName(),
                                                                  event->getEntryPointName());
    }
}

void Context::cancel(bool x) {
    getCurrentEvent()->cancel(x);
    mIsCancelled = true;
}

s32 Context::findEvent(const sead::SafeString& event_name,
                       const sead::SafeString& entry_point) const {
    for (s32 i = 0; i < mEvents.size(); ++i) {
        if (mEvents[i]->getEventName() == event_name &&
            mEvents[i]->getEntryPointName() == entry_point) {
            return i;
        }
    }
    return -1;
}

void Context::updateStatus() {
    getCurrentEvent()->updateStatus();
}

void Context::setFlag4() {
    getCurrentEvent()->setFlag4();
}

void Context::setActorBeingDeleted() {
    mIsActorBeingDeleted = true;
}

ActorBase* Context::getActorByPointer(act::Actor* actor) const {
    const auto* actor_mgr = getCurrentEventUnchecked()->getActorManager();
    return actor_mgr ? actor_mgr->getActorByPointer(actor) : nullptr;
}

ActorBase* Context::getActorByName(const sead::SafeString& name,
                                   const sead::SafeString& unique_name) const {
    const auto* actor_mgr = getCurrentEventUnchecked()->getActorManager();
    if (!actor_mgr)
        return nullptr;

    if (auto* actor = actor_mgr->getActorByName(name, unique_name))
        return actor;
    if (!unique_name.isEmpty())
        return nullptr;
    return actor_mgr->getActorByName(name, "0");
}

void Context::sub_7100DBA274() {
    for (s32 i = 0; i < mEvents.size(); ++i)
        mEvents.unsafeAt(i)->setFlag1000000000();
}

bool Context::shouldHideActor(act::Actor* actor) {
    return getCurrentEvent()->shouldHideActor(actor);
}

void Context::setNoDeleteCurrentActor(bool no_delete) {
    if (auto* actor_mgr = getCurrentEventUnchecked()->getActorManager())
        actor_mgr->setNoDeleteCurrentActor(no_delete);
}

sead::SafeString Context::getEventName() const {
    return getCurrentEvent()->getEventName();
}

sead::SafeString Context::getEntryPointName() const {
    return getCurrentEvent()->getEntryPointName();
}

bool Context::loadResources(bool x) {
    bool ret = true;
    for (s32 i = 0; i < mEvents.size(); ++i)
        ret &= mEvents[i]->loadResource(x);
    return ret;
}

}  // namespace ksys::evt
