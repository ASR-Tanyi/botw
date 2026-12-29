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
#include "KingSystem/Event/evtIGameEventSystem.h"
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

static s32 sNextEventId = 1;

// NON_MATCHING: the order of the stores for the ActionDoneHandler members
Event::Event(const InitArg& arg) {
    mId = sNextEventId++;
    sCurrentEvent = this;

    mHeap = arg.heap;
    mEventName = arg.event_name;
    mEntryPointName = arg.entry_point_name;
    auto* context = arg.context;
    mContext = context;
    mType = arg.type;
    if (!context->getLink().getMetadata().isForceNoChild() && arg.next_event)
        mNextEvent = arg.next_event;

    mHandler = Manager::instance()->getGameEventSystem()->makeEventHandler(arg, this);
    mMetadataBuffer = nullptr;

    mFlags = Flag(0);
    mFlags.change(Flag::ExistFadeIn, arg.exist_fade_in);
    mFlags.change(Flag::ExistFlagControl, arg.exist_flag_control);
    mFlags.change(Flag::AutoSave, arg.auto_save);
    mFlags.change(Flag::_100000, arg._50);
    mFlags.change(Flag::ExistGimmickReset, arg.exist_gimmick_reset);
    mFlags.change(Flag::ExistEnableCameraInput, arg.exist_enable_camera_input);
    mFlags.change(Flag::ExistDisableCameraInput, arg.exist_disable_camera_input);
    mFlags.change(Flag::PauseNonDemoMember, arg.pause_non_demo_member);
    mFlags.change(Flag::HideNonDemoMember, arg.hide_non_demo_member);
    mFlags.change(Flag::HideNonDemoMemberCharacter, arg.hide_non_demo_member_character);
    mFlags.change(Flag::DisableUnequip, arg.disable_unequip);
    mFlags.change(Flag::DisableUnlift, arg.disable_unlift);
    mFlags.change(Flag::DisableGetOffSunazarashi, arg.disable_get_off_sunazarashi);
    mFlags.change(Flag::NotFoundMovie, arg.not_found_movie);
    mFlags.change(Flag::EnableSquat, arg.enable_squat);
    mFlags.change(Flag::BlackFadeIn, !arg.fade_in_color);
    mFlags.change(Flag::BlackFadeOut, !arg.fade_out_color);
    mFlags.change(Flag::DemoEvent, arg.demo_event);
    mFlags.change(Flag::Async, arg.async);
    mFlags.change(Flag::HasMovie, arg.has_movie);
    mFlags.change(Flag::DisableEventStartInterval, arg.disable_event_start_interval);
    mFlags.change(Flag::VanishMotorcycle, arg.vanish_motorcycle);
    mFlags.change(Flag::ClothCenteredAtLocation, arg.cloth_centered_at_location);

    mTransition = arg.transition;
    if (arg.info)
        mInfo = *arg.info;

    if (sead::DynamicCast<act::Actor>(context->getLink().getLink().getProc(nullptr, nullptr)))
        mFlags.reset(Flag::_10000000000);

    mFrameRate = 1.0;
    sCurrentEvent = nullptr;
    _614 = sead::Vector2f::zero;
    _60c = _614;
    mEventFlow = nullptr;
    mNumVisibleOffActors = 0;
    mNumFrames = 9999;
    mResource = nullptr;
    mActorManager = nullptr;
    mWaitFrame = arg.wait_frame;

    if (mEventName == "Demo344_4")
        mFlags.set(Flag::_400000000000);

    if (context->getLink().getMetadata().is13() && !arg.movie && !arg.text_only_movie) {
        if (mFlags.isOn(Flag::PauseNonDemoMember) && mFlags.isOff(Flag::CountedAsAlive)) {
            Manager::instance()->incrementAliveEventFlowCount();
            mFlags.set(Flag::CountedAsAlive);
        }
        initNoPauseActors();
    }
}

// NON_MATCHING: mMetaDataPack should have a destructor
Event::~Event() {
    sCurrentEvent = this;

    if (mFlags.isOff(Flag::_2) && mResource && !mResource->isFlag800Set())
        delete mResource;
    if (mFlags.isOff(Flag::_1) && mActorManager)
        delete mActorManager;
    if (mHandler)
        delete mHandler;
    if (mMetadataBuffer)
        delete[] mMetadataBuffer;

    sCurrentEvent = nullptr;

    if (mFlags.isOn(Flag::CountedAsAlive)) {
        Manager::instance()->decrementAliveEventFlowCount();
        mFlags.reset(Flag::CountedAsAlive);
    }
    if (mFlags.isOn(Flag::_400000000000))
        act::Awareness::instance()->setEventActive(false);
}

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
    return type != Type::Async && type2 != Type::Async;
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
    init_();

    evfl::MetaDataPack::Builder builder;
    builder.SetNumEntries(64);
    builder.CalcMemSize();
    const s32 buffer_size = builder.GetRequiredSize();
    mMetadataBuffer = new (mHeap, std::nothrow_t()) char[buffer_size];
    builder.Build(&mMetaDataPack, {mMetadataBuffer, buffer_size});
    mHandler->init(&mMetaDataPack, getBaseProcLink());

    if (mFlags.isOn(Flag::PauseNonDemoMember) && mFlags.isOff(Flag::CountedAsAlive)) {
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
    start_();
}

void Event::hideActors() {
    if (mFlags.isOff(Flag::PauseNonDemoMember))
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

    if (mFlags.isOn(Flag::HideNonDemoMember)) {
        phys::System::instance()->setEntityContactListenerField91(true);
        mNumVisibleOffActors = mActorManager->getVisibleOffActorNames(&mVisibleOffActors);
        if (mNumVisibleOffActors > 0) {
            map::PlacementMgr::instance()->setActorsHidden(mVisibleOffActors, mNumVisibleOffActors,
                                                           true);
        }
    }
}

void Event::showHiddenActors() {
    if (mFlags.isOff(Flag::PauseNonDemoMember))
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

    if (mFlags.isOn(Flag::HideNonDemoMember)) {
        const s32 type = mType;
        if ((type == Type::FullPackage || type == Type::Load) && mNumVisibleOffActors > 0) {
            map::PlacementMgr::instance()->setActorsHidden(mVisibleOffActors, mNumVisibleOffActors,
                                                           false);
        }
        phys::System::instance()->setEntityContactListenerField91(false);
    }
}

BaseProcLinkForEvent* Event::getBaseProcLink() const {
    return &mContext->getLink();
}

bool Event::isPauseNonDemoMember() const {
    return mFlags.isOn(Flag::PauseNonDemoMember);
}

bool Event::calc() {
    sCurrentEvent = this;
    const bool finished = mHandler->calc();
    sCurrentEvent = nullptr;
    ++mNumFrames;
    return finished;
}

bool Event::sub_7100DB6C64() const {
    if (mFlags.isOn(Flag::DemoEvent))
        return s32(Type(mType)) != Type::Async;
    return mFlags.isOn(Flag::PauseNonDemoMember);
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
    if (mType == Type::Async)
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
