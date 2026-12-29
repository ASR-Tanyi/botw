#include "KingSystem/Event/evtManager.h"
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadScopedLock.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Event/evtActionContext.h"
#include "KingSystem/Event/evtActor.h"
#include "KingSystem/Event/evtContext.h"
#include "KingSystem/Event/evtEvent.h"
#include "KingSystem/Event/evtEventFlowMgr.h"
#include "KingSystem/Event/evtInfoData.h"
#include "KingSystem/Event/evtMetadata.h"
#include "KingSystem/Event/evtSysActors.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/Utils/Thread/MessageAck.h"
#include "KingSystem/Utils/Thread/MessageDispatcher.h"

namespace ksys::evt {

SEAD_SINGLETON_DISPOSER_IMPL(Manager)

// NON_MATCHING: the work buffer of the pending event list is aligned differently
Manager::Manager() : mMessageTransceiver(*this) {
    _1d3e8 = nullptr;
    _1d3e0 = nullptr;
    mCameraOffset.pos.set(0, 4, -4);
    mCameraOffset.at.set(0, 0, 5);
    mCameraOffset._14 = false;
    for (auto*& context : mContexts.mBuffer)
        context = nullptr;
    mActiveContext = nullptr;
    mPreviousContextMaybe = nullptr;
    _1d2f4.set(2);
}

Manager::~Manager() {
    if (mEventHeap)
        mEventHeap->destroy();
    mEventHeap = nullptr;
}

void Manager::initBeforeStageGenB() {
    _1d1b0.reset(2);
}

inline void Manager::clearPendingEvents() {
    const auto lock = sead::makeScopedLock(mPendingEventsCS);
    auto it = mPendingEvents.begin();
    const auto end = mPendingEvents.end();
    while (it != end) {
        auto* event = &*it;
        ++it;
        mPendingEvents.erase(event);
    }
}

// NON_MATCHING: the list node is copied differently when the pending events are cleared
void Manager::residentMgrFinish() {
    _1d1b0.set(2);
    for (auto* context : mContexts.mBuffer) {
        if (context)
            context->cancel(false);
    }
    mEventFlowMgr->unloadAll(false);
    _1d3e8 = nullptr;
    _1d3e0 = nullptr;
    clearPendingEvents();
}

// NON_MATCHING: the list node is copied differently when the pending events are cleared
void Manager::clearAllPendingEvents() {
    for (auto* context : mContexts.mBuffer) {
        if (context)
            context->cancel(false);
    }

    clearPendingEvents();
    _1d12c = true;
}

bool Manager::isEventStartableAir(const BaseProcLinkForEvent& link) const {
    const auto& metadata = link.getMetadata();
    if (metadata.getPriority() == Metadata::cAsyncPriority || metadata.isSkipIsStartableAirCheck())
        return true;

    al::ByamlIter iter;
    if (!InfoData::instance()->getEntry(&iter, metadata.getEventName().cstr(),
                                        metadata.getEntryPointName().cstr())) {
        return true;
    }

    bool is_startable_air = false;
    iter.tryGetBoolByKey(&is_startable_air, "is_startable_air");
    if (is_startable_air)
        return true;

    if (_1d108 && !_1d108->m21())
        return false;
    return true;
}

bool Manager::isEventStartableAir2(const BaseProcLinkForEvent& link) const {
    const auto& metadata = link.getMetadata();
    bool is_startable_air = false;
    if (metadata.getPriority() != Metadata::cAsyncPriority &&
        !metadata.isSkipIsStartableAirCheck()) {
        al::ByamlIter iter;
        if (InfoData::instance()->getEntry(&iter, metadata.getEventName().cstr(),
                                           metadata.getEntryPointName().cstr())) {
            iter.tryGetBoolByKey(&is_startable_air, "is_startable_air");
        }
    }
    return is_startable_air;
}

bool Manager::callEvent(const Metadata& metadata, act::Actor* actor, void* x) {
    if (actor && actor->isDeletedOrDeleting())
        return false;

    CallArg arg;
    arg.actor = actor;
    arg._40 = x;
    arg.metadata = &metadata;
    return callEvent(&arg);
}

bool Manager::callEvent(CallArg* arg) {
    s32 priority = 511;
    if (!doCallEvent(arg, &priority))
        return false;
    if (priority != Metadata::cAsyncPriority)
        _1d2f4.set(0x100);
    return true;
}

void Manager::handleAck(const MessageAck& ack) {
    if (ack.isDestinationValid() && ack.isSuccess())
        return;

    const auto type = ack.getType();
    if (type == MessageType(0x800008) || type == MessageType(0x800006))
        static_cast<ActionContext*>(ack.getUserData())->onFailure();
}

int Manager::handleMessage(const Message* message) {
    if (!message)
        return true;

    switch (u32(message->getType())) {
    case 0x800001:
    case 0x800002: {
        if (!message->getUserData())
            break;
        auto* link = static_cast<BaseProcLinkForEvent*>(message->getUserData());
        if (!link)
            break;
        auto* actor = link->getActor();
        if (actor && actor->isDeletedOrDeleting())
            break;

        CallArg arg;
        arg.actor = actor;
        arg.metadata = &link->getMetadata();
        s32 priority = 511;
        if (doCallEvent(&arg, &priority)) {
            if (priority != Metadata::cAsyncPriority)
                _1d2f4.set(0x100);
            link->reset();
        }
        break;
    }
    default:
        break;
    }
    return true;
}

bool Manager::sendMessage(const MesTransceiverId& dest, MessageType type, void* user_data) {
    if (MessageDispatcher::instance()->isProcessingOnCurrentThread())
        return mMessageTransceiver.sendMessageOnProcessingThread(dest, type, user_data, true);
    return mMessageTransceiver.sendMessage(dest, type, user_data, true);
}

bool Manager::getActiveEventName(const char** event_name, const char** entry_point) const {
    if (!mActiveContext)
        return false;
    if (event_name)
        *event_name = mActiveContext->getEventName().cstr();
    if (entry_point)
        *entry_point = mActiveContext->getEntryPointName().cstr();
    return true;
}

const char* Manager::getActiveEventName() const {
    if (!mActiveContext)
        return sead::SafeString().cstr();
    return mActiveContext->getEventName().cstr();
}

act::Actor* Manager::getStarterActor(act::Actor* actor) {
    auto* link = getBaseProcLinkForActorOrActiveLink(actor);
    if (!link)
        return nullptr;
    return sead::DynamicCast<act::Actor>(link->getProc(nullptr, nullptr));
}

act::BaseProcLink* Manager::getBaseProcLinkForActorOrActiveLink(act::Actor* actor) {
    if (actor) {
        for (s32 i = 0; i < cNumContexts; ++i) {
            if (mContexts[i] && mContexts[i]->getActorByPointer(actor))
                return &mContexts[i]->getLink().getLink();
        }
    }
    return mActiveContext ? &mActiveContext->getLink().getLink() : nullptr;
}

bool Manager::hasActiveEvent() const {
    return mActiveContext != nullptr;
}

void Manager::incrementAliveEventFlowCount() {
    mNumAliveEventFlows = sead::Mathi::min(mNumAliveEventFlows + 1, cNumPendingEvents);
}

void Manager::decrementAliveEventFlowCount() {
    mNumAliveEventFlows = sead::Mathi::max(mNumAliveEventFlows - 1, 0);
}

bool Manager::isNoEventFlowAlive() const {
    if (mPreviousContextMaybe)
        return true;
    return mNumAliveEventFlows <= 0;
}

bool Manager::isActiveEventExact(const sead::SafeString& name,
                                 const sead::SafeString& entry_point) const {
    return mActiveContext &&
           name == mActiveContext->getLink().getMetadata().getEventName().cstr() &&
           entry_point == mActiveContext->getLink().getMetadata().getEntryPointName().cstr();
}

bool Manager::isActiveEventTypeEquals1() const {
    if (!mActiveContext)
        return false;
    auto* event = mActiveContext->getCurrentEvent();
    if (event && event->getType() == 1)
        return true;
    return false;
}

Event* Manager::getActiveEvent2() const {
    return mActiveContext ? mActiveContext->getCurrentEvent() : nullptr;
}

act::BaseProcLink* Manager::getBaseProcLinkFromActiveEvent(const sead::SafeString& actor_name,
                                                           const sead::SafeString& unique_name) {
    if (!mActiveContext)
        return nullptr;
    auto* actor = mActiveContext->getActorByName(actor_name, unique_name);
    return actor ? &actor->getLink() : nullptr;
}

act::BaseProcLink* Manager::getArgumentActorLink() {
    auto* link = getBaseProcLinkFromActiveEvent("Argument", sead::SafeString::cEmptyString);
    if (!link)
        link = getBaseProcLinkFromActiveEvent("Current", sead::SafeString::cEmptyString);
    return link;
}

void Manager::setNoDeleteCurrentActor(bool no_delete) {
    if (mActiveContext)
        mActiveContext->setNoDeleteCurrentActor(no_delete);
}

bool Manager::getActiveEventEntryPointName(sead::BufferedSafeString* name) const {
    if (!mActiveContext)
        return false;
    name->copy(mActiveContext->getLink().getMetadata().getEntryPointName().cstr());
    return true;
}

bool Manager::checkEventCancel() const {
    if (!mActiveContext)
        return false;
    return mActiveContext->getCurrentEventUnchecked()->hasFlag(Event::Flag::_2000);
}

bool Manager::isActiveEventCancelled() const {
    if (!mActiveContext)
        return false;
    return mActiveContext->getCurrentEventUnchecked()->hasFlag(Event::Flag::_800000000000);
}

void Manager::initBeforeStageGen() {
    mNumFramesWithoutEvent = 999;
}

bool Manager::finishedLoadingResidentData() {
    bool ret = mSysActors->finishedLoading();
    mEventFlowMgr->calc(true);
    ret &= mEventFlowMgr->areAllEventFlowsReady();
    return ret;
}

void Manager::setFlags1000() {
    _1d2f4.set(0x1000);
}

bool Manager::eventResidentMgrFinished() {
    bool ret = true;
    for (auto* context : mContexts.mBuffer) {
        if (context)
            ret &= context->loadResources(false);
    }
    ret &= mEventFlowMgr->loadEventResourceForAllEventFlows(false);
    if (!ret)
        return false;

    for (s32 i = 0; i < cNumContexts; ++i) {
        if (mContexts.mBuffer[i])
            return false;
    }
    return mEventFlowMgr->areAllEventFlowsUnloaded();
}

bool Manager::loadAllEventResources(bool x) {
    bool ret = true;
    for (auto* context : mContexts.mBuffer) {
        if (context)
            ret &= context->loadResources(x);
    }
    ret &= mEventFlowMgr->loadEventResourceForAllEventFlows(x);
    return ret;
}

void Manager::sub_7100DB2884() {
    for (auto* context : mContexts.mBuffer) {
        if (context)
            context->sub_7100DBA274();
    }
}

Event* Manager::getActiveEvent() const {
    return mActiveContext ? mActiveContext->getCurrentEvent() : nullptr;
}

bool Manager::isActiveEvent(const sead::SafeString& name,
                            const sead::SafeString& entry_point) const {
    const auto* context = mActiveContext;
    if (!context)
        return false;
    const auto& metadata = context->getLink().getMetadata();
    if (name != metadata.getEventName().cstr())
        return false;
    return entry_point.isEmpty() || entry_point == metadata.getEntryPointName().cstr();
}

bool Manager::isActiveEvent(const BaseProcLinkForEvent& link) const {
    const auto& metadata = link.getMetadata();
    return isActiveEvent(metadata.getEventName().cstr(), metadata.getEntryPointName().cstr());
}

void Manager::unloadSceneChangeEventFlows() {
    auto*& mgr = mEventFlowMgr;
    if (_1d3e0) {
        mgr->unload(_1d3e0);
        _1d3e0 = nullptr;
    }
    if (_1d3e8) {
        mgr->unload(_1d3e8);
        _1d3e8 = nullptr;
    }
}

void Manager::setActorBeingDeletedOnContexts(act::Actor* actor) {
    for (auto* context : mContexts.mBuffer) {
        if (context && mActiveContext != context &&
            context->getLink().getLink().hasProcById(actor)) {
            context->setActorBeingDeleted();
        }
    }
}

}  // namespace ksys::evt
