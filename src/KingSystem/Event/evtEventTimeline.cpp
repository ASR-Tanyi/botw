#include "KingSystem/Event/evtEventTimeline.h"
#include <evfl/ResTimeline.h>
#include "KingSystem/Effect/eftSystem.h"
#include "KingSystem/Event/evtActorManager.h"
#include "KingSystem/Event/evtActorManagerBinder.h"
#include "KingSystem/Event/evtEventResource.h"
#include "KingSystem/Event/evtManager.h"

namespace ksys::evt {

long bindActorActions(evfl::TimelineObj& obj, EventActionBinder binder);

EventTimeline::EventTimeline(const InitArg& arg) : Event(arg) {
    mClipTableTimeline = Manager::instance()->getTimelineClipTable()->allocTimeline();
}

EventTimeline::~EventTimeline() {
    mTimelines.freeBuffer();
    Manager::instance()->getTimelineClipTable()->removeClips(mClipTableTimeline, true);
}

void EventTimeline::createResource() {
    mResource->initTimeline(mEventName);
}

long bindActorActions(evfl::TimelineObj& obj, EventActionBinder binder) {
    auto* res_timeline = obj.GetTimeline();

    ore::Array<const evfl::ResActor> actors{res_timeline->actors.Get(), res_timeline->num_actors};
    for (int actor_idx = 0; actor_idx < actors.size(); ++actor_idx) {
        ore::Array<const evfl::ResAction> actions{actors[actor_idx].actions.Get(),
                                                  actors[actor_idx].num_actions};
        for (int i = 0; i < actions.size(); ++i)
            obj.GetActBinder().RegisterAction(actor_idx, &actions[i]);
    }

    u8 ok;
    u8 failed;
    auto binder_ = binder;

    ok = false;
    failed = false;

    auto& evfl_bindings = obj.GetActBinder().GetBindings();
    for (auto b = evfl_bindings.begin(); b != evfl_bindings.end(); ++b) {
        if (!b->IsUsed() || !b->IsInitialized())
            continue;

        const auto* actor = b->GetActor();
        for (auto a = b->GetActions().begin(); a != b->GetActions().end(); ++a) {
            binder_.bind(a, a->res_action, actor, static_cast<ActorBase*>(b->GetUserData()));
            (a->handler ? ok : failed) = true;
        }
    }

    return int(ok) | (int(failed) << 8);
}

void EventTimeline::start_() {
    mTime = 0;
    mTimelines(0).Start(0);

    if (mFlags.isOn(Flag::ExistFlagControl)) {
        mFlags.reset(Flag::_400);
        mFlags.reset(Flag::_2000);
    } else {
        const bool is_forbid_skip = mResource->getDemoInfo().isForbidSkip();
        auto flags = mFlags;
        flags.reset(Flag::_400);
        flags.reset(Flag::_2000);
        if (!is_forbid_skip)
            flags.set(Flag::_400);
        mFlags = flags;
    }
}

s32 EventTimeline::getCurrentCutIdx() const {
    const f32 time = getFrameCount();
    const auto* timeline = mTimelines(0).GetTimeline();
    const auto* cuts = timeline->cuts.Get();
    for (s32 i = timeline->num_cuts - 1; i >= 0; --i) {
        if (cuts[i].start_time <= time)
            return i;
    }
    return 0;
}

inline f32 EventTimeline::getCutStartTime(s32 idx) const {
    const auto* timeline = mTimelines(0).GetTimeline();
    return timeline->cuts.Get()[sead::Mathi::clamp2(0, idx, timeline->num_cuts - 1)].start_time;
}

inline f32 EventTimeline::getCutDuration(s32 idx) const {
    const auto* timeline = mTimelines(0).GetTimeline();
    const auto* cuts = timeline->cuts.Get();
    const f32 end_time =
        idx < timeline->num_cuts - 1 ? cuts[idx + 1].start_time : timeline->duration;
    return end_time - cuts[idx].start_time;
}

bool EventTimeline::isFinished_() {
    const auto& timeline = mTimelines(0);
    const f32 time = timeline.GetTime();
    const f32 duration = timeline.GetTimeline()->duration;
    if (time >= duration) {
        mFlags.reset(Flag::_400);
        mFlags.reset(Flag::_2000);
    }
    return (time >= duration) & Manager::instance()->getFlags1d2f4().isOff(8);
}

f32 EventTimeline::getFrameCount() const {
    return mTimelines.getBufferPtr() ? mTimelines(0).GetTime() : 0.0f;
}

bool EventTimeline::m10(const evfl::ActionArg& arg) {
    const auto* clip = arg.res.clip;
    return clip->start_time + clip->duration >= mTimelines(0).GetTimeline()->duration;
}

void EventTimeline::m16() {}

void EventTimeline::m17() {}

void EventTimeline::m8(s32 command) {
    switch (Command(command)) {
    case Command::_1:
        mCommandFlags.set(4);
        break;
    case Command::_2:
        mCommandFlags.set(0x20);
        break;
    case Command::_3:
        mCommandFlags.set(8);
        break;
    case Command::_4:
        mCommandFlags.set(1);
        eft::System::instance()->sub_71011B8584(true);
        eft::System::instance()->sub_71011B8658(true);
        break;
    case Command::_5:
        mCommandFlags.reset(1);
        eft::System::instance()->sub_71011B8584(false);
        eft::System::instance()->sub_71011B8658(true);
        break;
    case Command::_6:
        mCommandFlags.reset(1);
        mCommandFlags.set(2);
        break;
    case Command::_7:
        mCommandFlags.set(0x10);
        break;
    }
    Manager::instance()->getFlags1d2f4().set(0x800);
}

void EventTimeline::printStatus(sead::BufferedSafeString* status) {
    if (isPlaying()) {
        status->format("[カット%d] %5.2f/%d  総時間:%5.2f/%d", getCurrentCutIdx() + 1,
                       getFrameCount() - getCutStartTime(getCurrentCutIdx()),
                       int(getCutDuration(getCurrentCutIdx())), getFrameCount(),
                       int(mTimelines(0).GetTimeline()->duration));
    } else {
        status->format(mHandler->getStatus());
    }
}

}  // namespace ksys::evt
