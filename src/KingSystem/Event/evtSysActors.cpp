#include "KingSystem/Event/evtSysActors.h"
#include <mc/seadCoreInfo.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/System/GameConfig.h"

namespace ksys::evt {

EventSysActors::EventSysActors() = default;

void EventSysActors::loadEventSystemActors(sead::Heap* heap) {
    if (int(GameConfig::getInstance()->getMode()) != GameConfig::Mode::_1)
        return;

    act::InstParamPack params;
    params->addSystemBits();

    for (auto& actor : mEventSystemActors) {
        act::ActorCreator::instance()->requestCreateActor("EventSystemActor", heap, &actor.handle,
                                                          &params, nullptr, 1);
    }

    mPools[0].name = "EventSystemActor";
    mPools[1].name = "SceneSoundCtrlTag";
    mPools[2].name = "SoundTriggerTag";
    for (s32 i = 0; i < mPools.size(); ++i) {
        auto& pool = mPools[i];
        for (auto& actor : pool.actors) {
            act::ActorCreator::instance()->requestCreateActor(pool.name.cstr(), heap, &actor.handle,
                                                              &params, nullptr, 1);
        }
    }
}

void EventSysActors::ActorHandle::ready() {
    if (link.hasProc() || !handle.isProcReady())
        return;

    auto* actor = sead::DynamicCast<act::Actor>(handle.releaseProc());
    link.acquire(actor, false);
    actor->getActorFlags2().set(act::Actor::ActorFlag2::NoDistanceCheck);
    _20 = true;
}

bool EventSysActors::finishedLoading() {
    if (int(GameConfig::getInstance()->getMode()) != GameConfig::Mode::_1)
        return true;

    bool finished = true;
    for (auto& actor : mEventSystemActors) {
        if (!actor.isReady()) {
            actor.ready();
            finished = false;
        }
    }
    for (auto& pool : mPools) {
        for (auto& actor : pool.actors) {
            if (!actor.isReady()) {
                actor.ready();
                finished = false;
            }
        }
    }
    return finished;
}

act::Actor* EventSysActors::getEventSystemActor() {
    const s32 core = sead::CoreInfo::getCurrentCoreId();
    return sead::DynamicCast<act::Actor>(mEventSystemActors[core].link.getProc(nullptr, nullptr));
}

bool EventSysActors::hasActor(const sead::SafeString& name) const {
    for (const auto& pool : mPools) {
        if (pool.name == name)
            return true;
    }
    return false;
}

act::Actor* EventSysActors::acquireActor(const sead::SafeString& name) {
    for (s32 i = 0; i < mPools.size(); ++i) {
        auto& pool = mPools[i];
        if (pool.name != name)
            continue;
        for (auto& actor : pool.actors) {
            if (actor.link.hasProc() && !actor.is_used) {
                actor.is_used = true;
                return sead::DynamicCast<act::Actor>(actor.link.getProc(nullptr));
            }
        }
    }
    return nullptr;
}

void EventSysActors::releaseActor(act::Actor* actor) {
    for (s32 i = 0; i < mPools.size(); ++i) {
        for (s32 j = 0; j < mPools[i].actors.size(); ++j) {
            if (sead::DynamicCast<act::Actor>(mPools[i].actors[j].link.getProc(nullptr)) == actor) {
                mPools[i].actors[j].is_used = false;
                break;
            }
        }
    }
}

}  // namespace ksys::evt
