#include "KingSystem/Event/evtEventFlowSet.h"
#include "Game/Actor/actNPC.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Event/evtEventFlow.h"
#include "KingSystem/Event/evtEventFlowActorSlot.h"
#include "KingSystem/Event/evtEventFlowMgr.h"
#include "KingSystem/Event/evtInfoData.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Quest/qstManager.h"
#include "KingSystem/Quest/qstQuest.h"
#include "KingSystem/Resource/Actor/resResourceAISchedule.h"
#include "KingSystem/Resource/Actor/resResourceActorLink.h"
#include "KingSystem/Utils/Byaml/Byaml.h"

namespace ksys::evt {

EventFlowSet::EventFlowSet() {
    _184 = sead::Vector2f::zero;
    _17c = _184;
    mLastUsedFrame = 0;
    mDistanceToPlayer = 0;
    mType = Type::Invalid;
}

void EventFlowSet::init(Type type, s32 frame, const sead::SafeString& name) {
    mName = name;
    mNumEventFlows = 0;
    mType = type;
    mLastUsedFrame = frame;
}

void EventFlowSet::clear(bool x) {
    for (s32 i = 0; i < mNumEventFlows; ++i) {
        if (x)
            mEventFlows[i]->unload(true);
        else if (!mEventFlows[i]->is120())
            mEventFlows[i]->unload(false);
    }
    mName.clear();
    mRefCount = 0;
    mNumEventFlows = 0;
}

void EventFlowSet::loadForActor(EventFlowActorSlot* slot) {
    if (mRefCount == 0) {
        auto* actor = slot->getActor();
        al::ByamlIter iter(actor->getParam()->getRes().mAISchedule->getData());

        al::ByamlIter default_timeline;
        if (iter.tryGetIterByKey(&default_timeline, "DefaultTimeline")) {
            if (slot->isAppendUniqueNameToEntryPointName())
                loadTimeline(default_timeline, slot->getActor(), slot->getActor()->getUniqueName());
            else
                loadTimeline(default_timeline, slot->getActor(), nullptr);
        } else {
            sead::FormatFixedSafeString<128> path(
                "%s.baischedule",
                actor->getParam()->getRes().mActorLink->getUsers().getAISchedule());
        }

        al::ByamlIter timelines;
        if (iter.tryGetIterByKey(&timelines, "ConditionalTimelines")) {
            for (s32 i = 0; i < timelines.getSize(); ++i) {
                al::ByamlIter timeline;
                if (!timelines.tryGetIterByIndex(&timeline, i))
                    continue;
                if (slot->isAppendUniqueNameToEntryPointName())
                    loadTimeline(timeline, slot->getActor(), slot->getActor()->getUniqueName());
                else
                    loadTimeline(timeline, slot->getActor(), nullptr);
            }
        }
    }
    ++mRefCount;
}

void EventFlowSet::loadTimeline(const al::ByamlIter& timeline, act::Actor* actor,
                                const char* unique_name) {
    if (mNumEventFlows >= mEventFlows.size())
        return;

    al::ByamlIter events;
    if (!timeline.tryGetIterByKey(&events, "TriggerEvents"))
        return;

    for (s32 i = 0; i < events.getSize(); ++i) {
        al::ByamlIter event;
        if (!events.tryGetIterByIndex(&event, i))
            continue;

        const char* entry = nullptr;
        bool is_pause_other_actors = false;
        const char* trigger = nullptr;
        event.tryGetStringByKey(&trigger, "Trigger");
        event.tryGetStringByKey(&entry, "EvflEntry");
        event.tryGetBoolByKey(&is_pause_other_actors, "IsPauseOtherActors");
        if (!is_pause_other_actors)
            continue;

        sead::FixedSafeString<128> entry_point;
        entry_point = entry;
        if (actor && sead::SafeString(trigger) == "Talk") {
            if (auto* npc = sead::DynamicCast<uking::act::NPCBase>(actor)) {
                const sead::SafeString talk_entry_point = npc->get9d8();
                if (!talk_entry_point.isEmpty())
                    entry_point = talk_entry_point;
            }
        }
        if (unique_name) {
            entry_point.append("_");
            entry_point.append(unique_name);
        }

        sead::FixedSafeString<64> name;
        if (actor)
            name = actor->getParam()->getRes().mActorLink->getUsers().getAISchedule();
        else
            name = mName;

        auto* flow =
            Manager::instance()->getEventFlowMgr()->load(name, entry_point, true, false, nullptr);
        if (flow)
            addEventFlow(flow);
    }
}

void EventFlowSet::loadForQuest() {
    if (mRefCount == 0) {
        auto* quest = qst::Manager::instance()->getQuest(mName);
        al::ByamlIter quest_iter(*quest->mDataIter);

        al::ByamlIter steps;
        if (quest_iter.tryGetIterByKey(&steps, "Steps")) {
            for (s32 i = 0; i < steps.getSize(); ++i) {
                al::ByamlIter step;
                if (!steps.tryGetIterByIndex(&step, i))
                    continue;

                al::ByamlIter actors;
                if (!step.tryGetIterByKey(&actors, "Actors"))
                    continue;

                for (s32 j = 0; j < actors.getSize(); ++j) {
                    al::ByamlIter actor;
                    if (!actors.tryGetIterByIndex(&actor, j))
                        continue;

                    al::ByamlIter default_timeline;
                    if (actor.tryGetIterByKey(&default_timeline, "DefaultTimeline")) {
                        loadTimeline(default_timeline, nullptr, nullptr);
                    } else {
                        sead::FormatFixedSafeString<128> path("%s.quest", quest->mName.cstr());
                    }

                    al::ByamlIter timelines;
                    if (actor.tryGetIterByKey(&timelines, "ConditionalTimelines")) {
                        for (s32 k = 0; k < timelines.getSize(); ++k) {
                            al::ByamlIter timeline;
                            if (!timelines.tryGetIterByIndex(&timeline, k))
                                continue;
                            loadTimeline(timeline, nullptr, nullptr);
                        }
                    }
                }
            }
        }
    }
    ++mRefCount;
}

void EventFlowSet::loadForEventTag(act::Actor* actor) {
    if (mRefCount == 0) {
        const char* event_name;
        const char* entry_point;
        if (actor->getMapObjIter().tryGetParamStringByKey(&event_name, "EventFlowName")) {
            if (!actor->getMapObjIter().tryGetParamStringByKey(&entry_point, "EventFlowEntryName"))
                entry_point = "";

            if (auto* flow = Manager::instance()->getEventFlowMgr()->load(event_name, entry_point,
                                                                          true, false, nullptr)) {
                addEventFlow(flow);
            }

            al::ByamlIter event;
            if (InfoData::instance()->getEntry(&event, event_name, entry_point)) {
                al::ByamlIter children;
                if (event.tryGetIterByKey(&children, "child")) {
                    for (s32 i = 0; i < children.getSize(); ++i) {
                        al::ByamlIter child;
                        if (!children.tryGetIterByIndex(&child, i))
                            continue;

                        const char* child_name;
                        const char* child_entry_point;
                        if (!child.tryGetStringByKey(&child_name, "file") ||
                            !child.tryGetStringByKey(&child_entry_point, "entry")) {
                            continue;
                        }

                        if (auto* flow = Manager::instance()->getEventFlowMgr()->load(
                                child_name, child_entry_point, true, false, nullptr)) {
                            addEventFlow(flow);
                        }
                    }
                }
            }
        }
    }
    mEventTag = actor;
    ++mRefCount;
}

void EventFlowSet::release(act::Actor* actor) {
    if (--mRefCount == 0)
        clear(true);
}

}  // namespace ksys::evt
