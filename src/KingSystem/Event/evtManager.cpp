#include "KingSystem/Event/evtManager.h"
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadScopedLock.h>
#include <resource/seadResource.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorSystem.h"
#include "KingSystem/Event/evtActionContext.h"
#include "KingSystem/Event/evtActor.h"
#include "KingSystem/Event/evtContext.h"
#include "KingSystem/Event/evtEvent.h"
#include "KingSystem/Event/evtEventFlowMgr.h"
#include "KingSystem/Event/evtEventPatroller.h"
#include "KingSystem/Event/evtEventResource.h"
#include "KingSystem/Event/evtInfoData.h"
#include "KingSystem/Event/evtManagerDebug.h"
#include "KingSystem/Event/evtMetadata.h"
#include "KingSystem/Event/evtSysActors.h"
#include "KingSystem/Event/evtTimelineClipTable.h"
#include "KingSystem/Resource/Event/resResourceDemo.h"
#include "KingSystem/Resource/Event/resResourceEventFlow.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "KingSystem/Utils/HeapUtil.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/Utils/Thread/MessageAck.h"
#include "KingSystem/Utils/Thread/MessageDispatcher.h"

namespace ksys::evt {

SEAD_SINGLETON_DISPOSER_IMPL(Manager)

// NON_MATCHING: the work buffer of the pending event list is aligned differently
Manager::Manager() : mMessageTransceiver(*this) {
    mSceneChangeEventFlows[1] = nullptr;
    mSceneChangeEventFlows[0] = nullptr;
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

void Manager::init(sead::Heap* heap, sead::Heap* debug_heap) {
    mEventHeap = util::DualHeap::tryCreate(0x300000, "EventHeap", heap,
                                           util::getDebugHeap() ?
                                               util::getDebugHeap() :
                                               act::ActorSystem::instance()->getEmergencyHeap(),
                                           sizeof(void*), sead::Heap::cHeapDirection_Forward, true);
    if (!mEventHeap)
        return;

    if (debug_heap) {
        mDebug = new (debug_heap) EventMgrDebug(debug_heap);
        mPatroller = new (debug_heap) EventPatroller;
    }

    res::Demo::registerFactory(mEventHeap);
    res::EventFlowchart::registerFactory(mEventHeap);
    res::EventTimeline::registerFactory(mEventHeap);

    mTimelineClipTable = new (mEventHeap) TimelineClipTable;
    mActionContexts = new (mEventHeap) ActionContexts;
    mEventFlowMgr = new (mEventHeap) EventFlowMgr(mEventHeap);
    _1d2e8 = new (mEventHeap) sead::SafeArray<Unk2, 200>;
    mSysActors = new (mEventHeap) EventSysActors;
}

void Manager::patrolPreCalc() {
    if (mDebug)
        mDebug->preCalc();
    if (mPatroller)
        mPatroller->preCalc();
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
    mSceneChangeEventFlows[1] = nullptr;
    mSceneChangeEventFlows[0] = nullptr;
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

f32 Manager::getClipTime(s32 idx) const {
    if (idx == cNoClip)
        return 0;
    return mTimelineClipTable->getClipTime(idx);
}

void Manager::removeClip(s32 idx) {
    if (idx != cNoClip)
        mTimelineClipTable->removeClip(idx);
}

f32 Manager::getClipDuration(s32 idx) const {
    return mTimelineClipTable->getClipDuration(idx);
}

bool Manager::sub_7100DB10B0(const char* action_name, act::Actor* actor, const char** out_1b8,
                             const char** out_1c0) const {
    for (s32 i = 0; i < cNumContexts; ++i) {
        if (!mContexts[i])
            continue;
        const auto* event_actor = mContexts[i]->getActorByPointer(actor);
        if (!event_actor)
            continue;
        if (out_1b8)
            *out_1b8 = event_actor->get1b8();
        if (out_1c0)
            *out_1c0 = event_actor->get1c0();
        return true;
    }
    return false;
}

EventXlinkInfo* Manager::getActiveEventXlinkInfo() const {
    if (!mActiveContext)
        return nullptr;
    const auto* resource = mActiveContext->getCurrentEventUnchecked()->getResource();
    return resource ? resource->getXlinkInfo() : nullptr;
}

bool Manager::shouldHideActor(act::Actor* actor) const {
    if (!mActiveContext)
        return false;
    const auto* event = mActiveContext->getCurrentEvent();
    if (event && event->getEntryPointName() == "RollResult_Npc_Bowling_StepStart")
        return false;
    return mActiveContext->shouldHideActor(actor);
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

void Manager::loadResidentEvents(sead::Heap* heap) {
    res::LoadRequest request;
    request.mRequester = "EventManager";
    request.mLoadCompressed = false;

    res::Handle handle;
    handle.load("Event/ResidentEvent.byml", &request);
    auto* resource = sead::DynamicCast<sead::DirectResource>(handle.getResource());

    al::ByamlIter events(resource->getRawData());
    for (s32 i = 0; i < events.getSize(); ++i) {
        al::ByamlIter event;
        if (!events.tryGetIterByIndex(&event, i))
            continue;

        const char* file = nullptr;
        const char* entry = nullptr;
        event.tryGetStringByKey(&file, "file");
        event.tryGetStringByKey(&entry, "entry");
        mEventFlowMgr->load(file, entry, true, true, nullptr);
    }

    mSysActors->loadEventSystemActors(heap);
}

void Manager::loadSceneChangeEventFlow(const sead::SafeString& event_name,
                                       const sead::SafeString& entry_point) {
    if (event_name.isEmpty())
        return;

    mSceneChangeEventName = event_name;
    mSceneChangeEventFlows[0] = mEventFlowMgr->load(event_name, entry_point, false, false, nullptr);

    al::ByamlIter info;
    if (!InfoData::instance()->getEntry(&info, event_name, entry_point))
        return;

    al::ByamlIter children;
    if (!info.tryGetIterByKey(&children, "child"))
        return;

    s32 idx = 1;
    for (s32 i = 0; i < children.getSize(); ++i) {
        al::ByamlIter child;
        if (children.tryGetIterByIndex(&child, i)) {
            if (idx > 1)
                break;

            const char* file;
            const char* entry;
            if (child.tryGetStringByKey(&file, "file") &&
                child.tryGetStringByKey(&entry, "entry")) {
                mSceneChangeEventFlows[idx++] =
                    mEventFlowMgr->load(file, entry, false, false, nullptr);
            }
        }
    }
}

void Manager::unloadSceneChangeEventFlows() {
    auto*& mgr = mEventFlowMgr;
    if (mSceneChangeEventFlows[0]) {
        mgr->unload(mSceneChangeEventFlows[0]);
        mSceneChangeEventFlows[0] = nullptr;
    }
    if (mSceneChangeEventFlows[1]) {
        mgr->unload(mSceneChangeEventFlows[1]);
        mSceneChangeEventFlows[1] = nullptr;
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
