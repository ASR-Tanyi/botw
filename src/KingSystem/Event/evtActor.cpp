#include "KingSystem/Event/evtActor.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/ActorSystem/actVillagerMgr.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Event/evtAction.h"
#include "KingSystem/Event/evtActorBinding.h"
#include "KingSystem/Event/evtActorManager.h"
#include "KingSystem/Event/evtEvent.h"
#include "KingSystem/Event/evtEventResource.h"
#include "KingSystem/Event/evtIGameEventSystem.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Event/evtQuery.h"
#include "KingSystem/Map/mapPlacementMgr.h"

namespace ksys::evt {

ActorBase::ActorBase(ActorBinding* binding, ActorManager* manager, sead::Heap* heap)
    : mRes(binding->getRes()), mManager(manager) {
    mName = binding->getActorName();
    mSubName = binding->getActorSubName();
    mHeap = heap;

    const auto& actions = binding->getActions();
    if (actions.size() > 0) {
        mActions.allocBuffer(actions.size(), heap);
        for (s32 i = 0; i < actions.size(); ++i) {
            const auto* action = actions[i];
            mActions.pushBack(
                Manager::instance()->getGameEventSystem()->makeAction(action, this, heap));
        }
    }

    const auto& queries = binding->getQueries();
    if (queries.size() > 0) {
        mQueries.allocBuffer(queries.size(), heap);
        for (s32 i = 0; i < queries.size(); ++i) {
            const auto* query = queries[i];
            mQueries.pushBack(
                Manager::instance()->getGameEventSystem()->makeQuery(query, this, heap));
        }
    }
}

ActorBase::~ActorBase() = default;

ActionBase* ActorBase::getAction(const evfl::ResAction* action) const {
    for (s32 i = 0; i < mActions.size(); ++i) {
        auto* it = mActions[i];
        if (it->getRes() == action)
            return it;
    }
    return nullptr;
}

Query* ActorBase::getQuery(const evfl::ResQuery* query) const {
    for (s32 i = 0; i < mQueries.size(); ++i) {
        auto* it = mQueries[i];
        if (it->getRes() == query)
            return it;
    }
    // This is the same loop as the one above.
    for (s32 i = 0; i < mQueries.size(); ++i) {
        auto* it = mQueries[i];
        if (it->getRes() == query)
            return it;
    }
    return nullptr;
}

bool ActorBase::isCreated() const {
    const s32 state = mState;
    if (state >= State::_9 && state <= State::_13)
        return true;

    switch (state) {
    case State::_14:
    case State::_15:
    case State::_16:
    case State::_17:
    case State::_18:
    case State::_19:
    case State::_20:
    case State::_27:
        return true;
    default:
        return false;
    }
}

void ActorBase::findActor(FindResult* result) {
    const auto event_pos = mManager->getEvent()->getMtx().getTranslation();
    act::Actor* closest_actor = nullptr;
    f32 min_distance_sq = sead::Mathf::maxNumber();

    using Filter = act::BaseProcMgr::ProcFilter;
    act::BaseProcMgr::ProcFilters filters;
    filters.set(Filter::Sleeping);
    filters.set(Filter::DeletedOrDeleting);
    filters.set(Filter::Initializing);
    {
        act::BaseProcMgr::ProcIteratorContext it(*act::BaseProcMgr::instance(), filters);
        while (auto* proc = it.next()) {
            auto* actor = sead::DynamicCast<act::Actor>(proc);
            if (!actor)
                continue;
            if (actor->getName() != mName)
                continue;

            if (!_1b0) {
                if (mSubName.isEmpty()) {
                    if (actor->getUniqueName())
                        continue;
                } else {
                    if (!actor->getUniqueName())
                        continue;
                    if (mSubName != actor->getUniqueName())
                        continue;
                }
            }

            const f32 distance_sq = (actor->getMtx().getTranslation() - event_pos).squaredLength();
            if (distance_sq < min_distance_sq) {
                min_distance_sq = distance_sq;
                closest_actor = actor;
            }
        }
    }

    result->actor = closest_actor;
    if (closest_actor)
        result->status = 0;
}

bool ActorBase::m6() {
    if (mState == State::_21)
        mState = State::_22;
    return true;
}

void ActorBase::m8() {
    mFlags.set(1);
    sub_7100DAB470();
}

void ActorBase::sub_7100DAB470() {
    auto* actor = sead::DynamicCast<act::Actor>(mLink.getProc(nullptr));
    if (!actor)
        return;

    if (mFlags.isOn(8)) {
        actor->setMtx(_178, true, true);
        actor->nullsub_4648();
    }

    if (mManager->getResource()->getDemoInfo().isWithTransAnimation())
        actor->set7d0(&_118);
}

void ActorBase::sleep() {
    if (mState != State::_9 && mState != State::_10)
        return;

    if (auto* actor = sead::DynamicCast<act::Actor>(mLink.getProc(nullptr)))
        actor->sleep(act::BaseProc::SleepWakeReason::_0);
}

void ActorBase::calc() {
    if (mFlags.isOff(1))
        return;

    for (s32 i = 0; i < mActions.size(); ++i) {
        auto* action = mActions[i];
        if (mState == State::_6)
            create();
        else if (_1b4 && !mLink.hasProc())
            mState = State::_6;
        action->calc();
    }
}

void ActorBase::m12() {
    if (auto* actor = sead::DynamicCast<act::Actor>(mLink.getProc(nullptr))) {
        actor->wakeUp(act::BaseProc::SleepWakeReason::_0);
        if (!actor->getMapObject() && actor->getRootAi()->getI() != 5)
            actor->getRootAi()->setI(1);

        if (_1b1 && mManager->getEvent()->sub_7100DB6C64())
            actor->x_15(mManager->getEvent(), nullptr);
    }
    _1b1 = false;

    auto* actor = sead::DynamicCast<act::Actor>(mLink.getProc(nullptr));
    if (!actor)
        return;

    if (actor->isVillager())
        map::PlacementMgr::instance()->getVillagerMgr()->x_4(actor, 5);
    actor->fadeInWakeUp(act::BaseProc::SleepWakeReason::_0);
    actor->fadeInWakeUp(act::BaseProc::SleepWakeReason(1));
}

bool ActorBase::areActionsFinished() const {
    for (s32 i = 0; i < mActions.size(); ++i) {
        if (!mActions[i]->isFinished())
            return false;
    }
    return true;
}

void ActorBase::resetActionContexts() {
    for (s32 i = 0; i < mActions.size(); ++i)
        mActions[i]->resetContexts();
}

}  // namespace ksys::evt
