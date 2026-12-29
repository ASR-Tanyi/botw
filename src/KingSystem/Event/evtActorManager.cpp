#include "KingSystem/Event/evtActorManager.h"
#include <container/seadSafeArray.h>
#include <evfl/Action.h>
#include <evfl/Query.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Event/evtAction.h"
#include "KingSystem/Event/evtActionContext.h"
#include "KingSystem/Event/evtActor.h"
#include "KingSystem/Event/evtActorBindings.h"
#include "KingSystem/Event/evtEvent.h"
#include "KingSystem/Event/evtEventResource.h"
#include "KingSystem/Event/evtIGameEventSystem.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Event/evtQuery.h"
#include "KingSystem/Game/gameEventSystemQuery.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectEvent.h"

namespace ksys::evt {

ActorManager::ActorManager(Event* event) : mEvent(event) {
    _50 = sead::Vector2f::zero;
    _48 = _50;
}

void ActorManager::allocActors(ActorBindings* bindings, sead::Heap* heap, EventFlow* flow) {
    if (bindings->getNumBindings() > 0) {
        mActors.allocBuffer(bindings->getNumBindings(), heap);

        for (s32 i = 0; i < bindings->getNumBindings(); ++i) {
            auto* binding = bindings->getBinding(i);
            auto* actor = Manager::instance()->getGameEventSystem()->makeActor(binding, this, heap);
            actor->init(binding, flow);
            mActors.pushBack(actor);
        }
    }
    mState = State::_0;
}

ActorManager::~ActorManager() {
    for (s32 i = 0; i < mActors.size(); ++i) {
        auto* actor = mActors[i];
        if (actor)
            delete actor;
    }
    mActors.freeBuffer();
}

bool ActorManager::createActors(ActorBindings* bindings) {
    bool ready = true;
    for (s32 i = 0; i < mActors.size(); ++i) {
        auto* actor = mActors.unsafeAt(i);
        if (actor->create())
            continue;

        if (actor->isState26()) {
            actor->init(bindings->getBinding(i), nullptr);
            ++mNumReinitializedActors;
        }

        if (!actor->isInvalid())
            ready &= actor->isState6();
    }

    if (!ready)
        return false;

    mState = State::_1;
    return true;
}

void ActorManager::sub_7100DA2700(bool a1, bool a2) {
    for (s32 i = 0; i < mActors.size(); ++i)
        mActors.unsafeAt(i)->m5(a1, a2);
    mState = State::_2;
    _44 = 0;
}

bool ActorManager::sub_7100DA2774(bool a1, bool a2) {
    bool ready = true;
    for (s32 i = 0; i < mActors.size(); ++i)
        ready &= mActors.unsafeAt(i)->m6();

    if (!ready)
        return false;

    for (s32 i = 0; i < mActors.size(); ++i)
        mActors.unsafeAt(i)->m7(a1, a2);

    mState = State::_3;
    return true;
}

void ActorManager::callActorStuff() {
    for (s32 i = 0; i < mActors.size(); ++i)
        mActors.unsafeAt(i)->m8();
}

void ActorManager::sleepActors() {
    for (s32 i = 0; i < mActors.size(); ++i)
        mActors[i]->sleep();
}

void ActorManager::calcActors() {
    for (s32 i = 0; i < mActors.size(); ++i)
        mActors.unsafeAt(i)->calc();
}

void ActorManager::actionHandler(const evfl::ActionArg& arg, evfl::ActionDoneHandler handler) {
    static_cast<ActionBase*>(arg.action_user_data)->handle(arg, std::move(handler));
}

int ActorManager::queryHandler(const evfl::QueryArg& arg) {
    auto* query = static_cast<Query*>(arg.query_user_data);
    auto* actor = sead::DynamicCast<act::Actor>(query->getActor()->getLink().getProc(nullptr));
    if (!actor)
        return 0;
    if (query->isSystemQuery())
        return game::doEventSystemQuery(arg);
    return query->doQuery(arg);
}

ActorBase* ActorManager::getActorByName(const sead::SafeString& name,
                                        const sead::SafeString& sub_name) {
    for (s32 i = 0; i < mActors.size(); ++i) {
        auto* actor = mActors[i];
        if (actor->getName() == name && actor->getSubName() == sub_name)
            return actor;
    }
    return nullptr;
}

ActorBase* ActorManager::getActorByPointer(act::Actor* actor) {
    for (s32 i = 0; i < mActors.size(); ++i) {
        auto* event_actor = mActors[i];
        if (event_actor->getLink().hasProcById(actor))
            return event_actor;
    }
    return nullptr;
}

ActorBase* ActorManager::getActorByName(const sead::SafeString& name,
                                        const sead::SafeString& sub_name) const {
    for (s32 i = 0; i < mActors.size(); ++i) {
        auto* actor = mActors[i];
        if (actor->getName() == name && actor->getSubName() == sub_name)
            return actor;
    }
    return nullptr;
}

ActorBase* ActorManager::getActorByPointer(act::Actor* actor) const {
    for (s32 i = 0; i < mActors.size(); ++i) {
        auto* event_actor = mActors[i];
        if (event_actor->getLink().hasProcById(actor))
            return event_actor;
    }
    return nullptr;
}

bool ActorManager::hasActor(const sead::SafeString& name) const {
    for (s32 i = 0; i < mActors.size(); ++i) {
        const auto* actor = mActors[i];
        if (!actor->isCreated())
            continue;

        const sead::FormatFixedSafeString<64> far_name("%s_Far", actor->getName().cstr());
        if (actor->getName() == name || far_name == name)
            return true;
    }
    return false;
}

bool ActorManager::addVisibleOffActorName(sead::SafeArray<sead::FixedSafeString<64>, 8>* names,
                                          const sead::SafeString& name, s32* num_names) const {
    if (name.isEmpty())
        return false;

    for (s32 i = 0; i < *num_names; ++i) {
        if (name == (*names)[i])
            return true;
    }

    (*names)[(*num_names)++].copy(name);
    return true;
}

s32 ActorManager::getVisibleOffActorNames(
    sead::SafeArray<sead::FixedSafeString<64>, 8>* names) const {
    s32 num_names = 0;
    for (s32 i = 0; i < mActors.size(); ++i) {
        auto* actor = sead::DynamicCast<act::Actor>(mActors[i]->getLink().getProc(nullptr));
        if (!actor)
            continue;

        const auto* param = actor->getParam();
        if (!param || !param->getRes().mGParamList)
            continue;

        const auto* event = param->getRes().mGParamList->getEvent();
        if (!event)
            continue;

        addVisibleOffActorName(names, event->mVisibleOffActor1.ref(), &num_names) &&
            addVisibleOffActorName(names, event->mVisibleOffActor2.ref(), &num_names) &&
            addVisibleOffActorName(names, event->mVisibleOffActor3.ref(), &num_names) &&
            addVisibleOffActorName(names, event->mVisibleOffActor4.ref(), &num_names) &&
            addVisibleOffActorName(names, event->mVisibleOffActor5.ref(), &num_names) &&
            addVisibleOffActorName(names, event->mVisibleOffActor6.ref(), &num_names) &&
            addVisibleOffActorName(names, event->mVisibleOffActor7.ref(), &num_names) &&
            addVisibleOffActorName(names, event->mVisibleOffActor8.ref(), &num_names);
    }
    return num_names;
}

void ActorManager::sub_7100DA34E8() {
    for (s32 i = 0; i < mActors.size(); ++i) {
        auto* event_actor = mActors[i];
        auto* actor = sead::DynamicCast<act::Actor>(event_actor->getLink().getProc(nullptr));
        if (actor) {
            if (sub_7100DC36F4(actor, mResource->getASLoader(), mResource->getModelRes(), false))
                event_actor->set1b2(true);
        } else if (!event_actor->isInvalid() && !event_actor->isState27() &&
                   !event_actor->isState6()) {
            mEvent->sub_7100DB8B04();
        }
    }
}

bool ActorManager::areActionsFinished() const {
    for (s32 i = 0; i < mActors.size(); ++i) {
        if (!mActors[i]->areActionsFinished())
            return false;
    }
    return true;
}

bool ActorManager::sub_7100DA3698() const {
    for (s32 i = 0; i < mActors.size(); ++i) {
        const auto& actions = mActors.unsafeAt(i)->getActions();
        for (s32 j = 0; j < actions.size(); ++j) {
            const auto* action = actions[j];
            for (s32 k = 0; k < action->getInstances().size(); ++k) {
                const auto* context = action->getInstances()[k].context;
                if (context && !context->isInactive())
                    return false;
            }
        }
    }
    return true;
}

void ActorManager::sub_7100DA375C() {
    struct Entry {
        ActionBase* action;
        ActionBase::Instance* instance;
    };
    sead::SafeArray<Entry, 32> entries;
    s32 num_entries = 0;

    for (s32 i = 0; i < mActors.size(); ++i) {
        const auto& actions = mActors.unsafeAt(i)->getActions();
        for (s32 j = 0; j < actions.size(); ++j) {
            for (auto& instance : actions[j]->getInstances().mBuffer) {
                if (instance.context &&
                    instance.context->getStatus() == ActionContext::Status::_6) {
                    auto* action = actions[j];
                    entries[num_entries] = {action, &instance};
                    ++num_entries;
                }
            }
        }
    }

    for (s32 i = 0; i < num_entries; ++i)
        entries[i].action->finish(entries[i].instance);
}

void ActorManager::resetActionContexts() {
    for (s32 i = 0; i < mActors.size(); ++i)
        mActors[i]->resetActionContexts();
}

}  // namespace ksys::evt
