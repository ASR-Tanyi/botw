#include "KingSystem/Event/evtResidentEvent.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Event/evtCallArg.h"
#include "KingSystem/Event/evtEventFlowMgr.h"
#include "KingSystem/Event/evtManager.h"

namespace ksys::evt {

ResidentEvent::ResidentEvent() = default;

ResidentEvent::~ResidentEvent() = default;

void ResidentEvent::initWithName(act::Actor* actor, const sead::SafeString& event_name,
                                 const sead::SafeString& entry_point_name) {
    unloadEvent();
    mLink.reset();
    Metadata metadata(event_name.cstr(), entry_point_name.cstr());
    mLink.init(actor, metadata);
    mActor = actor;
}

void ResidentEvent::unloadEvent() {
    if (!mEventFlow)
        return;
    auto* mgr = Manager::instance();
    if (!mgr || !mgr->getEventFlowMgr())
        return;
    mgr->getEventFlowMgr()->unload(mEventFlow);
    mEventFlow = nullptr;
}

void ResidentEvent::initWithMetadata(act::Actor* actor, const Metadata& metadata) {
    unloadEvent();
    mLink.init(actor, metadata);
    mActor = actor;
}

bool ResidentEvent::callEvent(bool x) {
    auto* mgr = Manager::instance();
    if (!mgr)
        return false;

    CallArg arg;
    arg._31 = x;
    arg._32 = mLink.is178();
    arg._33 = mLink.is179();
    arg.metadata = &mLink.getMetadata();
    arg.actor = mActor;
    return mgr->callEvent(&arg);
}

bool ResidentEvent::callEvent(CallArg* arg) {
    auto* mgr = Manager::instance();
    if (!mgr)
        return false;
    return mgr->callEvent(arg);
}

bool ResidentEvent::sendMessageToEventMgrActor(act::Actor* actor) {
    if (!actor)
        return false;
    auto* mgr = Manager::instance();
    if (!mgr)
        return false;
    actor->sendMessage(mgr->getMessageTransceiverId(), MessageType(0x800002), &mLink, true);
    return true;
}

bool ResidentEvent::loadEvent() {
    if (mEventFlow)
        return false;
    auto* mgr = Manager::instance();
    if (!mgr || !mgr->getEventFlowMgr())
        return false;
    mEventFlow = mgr->getEventFlowMgr()->load(mLink.getMetadata().getEventName().cstr(),
                                              mLink.getMetadata().getEntryPointName().cstr());
    return mEventFlow != nullptr;
}

}  // namespace ksys::evt
