#include "KingSystem/Event/evtEvent.h"
#include "KingSystem/ActorSystem/Awareness/actAwareness.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/Event/evtActorBindings.h"
#include "KingSystem/Event/evtActorManager.h"
#include "KingSystem/Event/evtContext.h"
#include "KingSystem/Event/evtEventFlow.h"
#include "KingSystem/Event/evtEventFlowMgr.h"
#include "KingSystem/Event/evtEventResource.h"
#include "KingSystem/Event/evtEventXlinkInfo.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Event/evtOrderParam.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Physics/System/physSystem.h"
#include "KingSystem/Sound/sndSoundMgr.h"
#include "KingSystem/System/PlayReportMgr.h"

namespace ksys {
// TODO: move this to a header.
s32 getSceneStatus();
}  // namespace ksys

namespace ksys::evt {

Event* Event::sCurrentEvent;

Event::Event() {}

// NON_MATCHING: addressing of the static variables
const char* getCurrentEventForReport() {
    if (EventFlow::sCurrentEventFlow) {
        static sead::FixedSafeString<128> sBuffer;
        sBuffer.format("[evt:%s<%s>]", EventFlow::sCurrentEventFlow->getEventName().cstr(),
                       EventFlow::sCurrentEventFlow->getEntryPointName().cstr());
        return sBuffer.cstr();
    }

    if (Event::sCurrentEvent) {
        static sead::FixedSafeString<128> sBuffer;
        sBuffer.format("[evt:%s<%s>]", Event::sCurrentEvent->getEventName().cstr(),
                       Event::sCurrentEvent->getEntryPointName().cstr());
        return sBuffer.cstr();
    }

    return "[evt ファイル不明]";
}

bool Event::isEventTypeNotMovieWithNoPath() const {
    const s32 type = mType;
    const s32 type2 = Type(mType);
    return type != Type::_3 && type2 != Type::_3;
}

void Event::createResourceAndActorManager(bool x) {
    mFlags.reset(Flag::_8);
    mFlags.change(Flag::_40000000000, x);
    mResource = new (mHeap) EventResource(mHeap);
    mActorManager = new (mHeap) ActorManager(this);

    sCurrentEvent = this;
    if (auto* mgr = PlayReportMgr::instance())
        mgr->reportDebug("Event", getCurrentEventForReport());
    mHandler->m4();
    sCurrentEvent = nullptr;

    if (mFlags.isOn(Flag::_400000000000))
        act::Awareness::instance()->setEventActive(true);
    mFlags.set(Flag::_20000000000);
}

void Event::acquireEventFlow() {
    auto* flow =
        Manager::instance()->getEventFlowMgr()->acquireEventFlow(mEventName, mEntryPointName);
    if (flow) {
        if (mResource)
            delete mResource;
        mResource = flow->getResource();
        mEventFlow = flow;
    } else {
        createResource();
    }

    if (sub_7100DB6C64()) {
        if (auto* actor = sead::DynamicCast<act::Actor>(
                mContext->getLink().getLink().getProc(nullptr, nullptr))) {
            actor->x_15(this, nullptr);
        }
    }
    mFlags.set(Flag::_2);
}

s32 Event::updateResourceLoad() {
    if (mResource->isFlag800Set())
        return 1;
    if (!mResource->processResourceLoad(false))
        return 0;
    if (mResource->hasFailedToLoad() || mResource->getActorBindings()->getNumBindings() == 0)
        return 2;
    mResource->addExtraModelRes(&mExtraModelRes);
    return 1;
}

void Event::init() {
    mActorManager->sub_7100DA34E8();
    m11();

    evfl::MetaDataPack::Builder builder;
    builder.SetNumEntries(64);
    builder.CalcMemSize();
    const s32 buffer_size = builder.GetRequiredSize();
    mMetadataBuffer = new (mHeap, std::nothrow_t()) char[buffer_size];
    builder.Build(&mMetaDataPack, {mMetadataBuffer, buffer_size});
    mHandler->init(&mMetaDataPack, getBaseProcLink());

    if (mFlags.isOn(Flag::_1000000) && mFlags.isOff(Flag::CountedAsAlive)) {
        Manager::instance()->incrementAliveEventFlowCount();
        mFlags.set(Flag::CountedAsAlive);
    }
    initNoPauseActors();
}

bool Event::finalize(bool x, bool y) {
    if (!mActorManager->sub_7100DA2774(x, y) || !mResource->areCameraAndModelAndXlinkReady())
        return false;

    if (mActorManager)
        delete mActorManager;
    mActorManager = nullptr;

    if (mResource->isFlag800Set()) {
        if (mResource->getXlinkInfo())
            mResource->getXlinkInfo()->reset();
        mEventFlow->setState3();
        mEventFlow = nullptr;
    } else if (mResource) {
        delete mResource;
    }
    mResource = nullptr;
    return true;
}

void Event::start() {
    mActorManager->callActorStuff();
    if (auto* xlink_info = mResource->getXlinkInfo())
        xlink_info->onEventStart(this);
    if (snd::SoundMgr::instance() && snd::SoundMgr::instance()->get58())
        snd::SoundMgr::instance()->get58()->onEventStart(mEventName);
    m13();
}

void Event::hideActors() {
    if (mFlags.isOff(Flag::_1000000))
        return;

    {
        act::BaseProcMgr::ProcFilters filters;
        filters.set(act::BaseProcMgr::ProcFilter::SkipAccessCheck);
        act::BaseProcMgr::ProcIteratorContext it(*act::BaseProcMgr::instance(), filters);
        while (auto* proc = it.next()) {
            if (auto* actor = sead::DynamicCast<act::Actor>(proc)) {
                if (shouldHideActor(actor))
                    actor->m118(true);
                else
                    actor->m118(false);
            }
        }
    }

    if (mFlags.isOn(Flag::_2000000)) {
        phys::System::instance()->setEntityContactListenerField91(true);
        mNumVisibleOffActors = mActorManager->getVisibleOffActorNames(&mVisibleOffActors);
        if (mNumVisibleOffActors > 0) {
            map::PlacementMgr::instance()->setActorsHidden(mVisibleOffActors, mNumVisibleOffActors,
                                                           true);
        }
    }
}

void Event::showHiddenActors() {
    if (mFlags.isOff(Flag::_1000000))
        return;

    {
        act::BaseProcMgr::ProcFilters filters;
        filters.set(act::BaseProcMgr::ProcFilter::SkipAccessCheck);
        filters.set(act::BaseProcMgr::ProcFilter::Sleeping);
        act::BaseProcMgr::ProcIteratorContext it(*act::BaseProcMgr::instance(), filters);
        while (auto* proc = it.next()) {
            if (auto* actor = sead::DynamicCast<act::Actor>(proc))
                actor->m118(false);
        }
    }

    if (mFlags.isOn(Flag::_2000000)) {
        const s32 type = mType;
        if ((type == Type::_0 || type == Type::_1) && mNumVisibleOffActors > 0) {
            map::PlacementMgr::instance()->setActorsHidden(mVisibleOffActors, mNumVisibleOffActors,
                                                           false);
        }
        phys::System::instance()->setEntityContactListenerField91(false);
    }
}

BaseProcLinkForEvent* Event::getBaseProcLink() const {
    return &mContext->getLink();
}

bool Event::isFlag1000000Set() const {
    return mFlags.isOn(Flag::_1000000);
}

bool Event::calc() {
    sCurrentEvent = this;
    const bool finished = mHandler->calc();
    sCurrentEvent = nullptr;
    ++mNumFrames;
    return finished;
}

bool Event::sub_7100DB6C64() const {
    if (mFlags.isOn(Flag::_200000000))
        return s32(Type(mType)) != Type::_3;
    return mFlags.isOn(Flag::_1000000);
}

void Event::updateStatus() {
    mHandler->updateStatus();
}

void Event::setupActors() {
    mActorManager->setResource(mResource);
    mActorManager->allocActors(mResource->getActorBindings(), mHeap, mEventFlow);
    mFlags.set(Flag::_1);
}

void Event::initActors() {
    mActorManager->createActors(mResource->getActorBindings());
}

void Event::setFlag4() {
    mFlags.set(Flag::_4);
}

void Event::onNextEvent(Event* next) {
    mHandler->onNextEvent(next);
    if ((next->getType() == 0 && next->hasFlag(Flag::_2000)) ||
        (next->getType() != 0 && next->hasFlag(Flag::_1000000000000))) {
        mFlags.set(Flag::_800000000000);
    } else {
        mFlags.reset(Flag::_800000000000);
    }
}

const char* Event::getStatus() {
    return mHandler->getStatus();
}

bool Event::isPlaying() {
    return mHandler->isPlaying();
}

void Event::printStatus(sead::BufferedSafeString* status) {
    if (mHandler->isPlaying())
        status->format("%5.2f", getFrameCount());
    else
        status->format("%s", mHandler->getStatus());
}

void Event::sub_7100DB8AB4() {
    mActorManager->sub_7100DA3698();
}

void Event::sub_7100DB8ABC() {
    mNumFrames = 0;
    mFlags.set(Flag::_1000);
    mFlags.set(Flag::_2000);
    mActorManager->sub_7100DA375C();
    mFlags.reset(Flag::_1000);
    mFlags.reset(Flag::_2000000000);
}

bool Event::sub_7100DB8B04() const {
    if (mType == Type::_3)
        return false;
    if (mFlags.isOn(Flag::_20) || mFlags.isOn(Flag::_40))
        return false;
    if (getSceneStatus() == 4)
        return false;
    return mFlags.isOff(Flag::_1000000000);
}

void Event::exit() {
    mFlags.set(Flag::_40);
    if (mResource)
        mResource->sub_7100DC3698();
}

void Event::cancel(bool x) {
    mFlags.set(Flag::_20);
    mFlags.change(Flag::_80, x);
    if (mResource)
        mResource->sub_7100DC3698();
}

bool Event::loadResource(bool x) {
    return mResource ? mResource->load(x) : true;
}

}  // namespace ksys::evt
