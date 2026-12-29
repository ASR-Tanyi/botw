#include "KingSystem/Event/evtEventFlowchart.h"
#include "KingSystem/Event/evtActorManager.h"
#include "KingSystem/Event/evtActorManagerBinder.h"
#include "KingSystem/Event/evtEventResource.h"
#include "KingSystem/Event/evtResourceFlowchart.h"
#include "KingSystem/System/VFR.h"

namespace ksys::evt {

long bindActors(evfl::FlowchartContext& context, EventActorBinder binder);
long bindActorActions(evfl::FlowchartContext& context, EventActionBinder binder);
long bindActorQueries(evfl::FlowchartContext& context, EventQueryBinder binder);

void EventFlowchart::createResource() {
    mResource->initFlowchart(mEventName, mEntryPointName);
}

EventFlowchart::~EventFlowchart() = default;

void EventFlowchart::init_() {
    mResource->getFlowchart()->buildFlowchart(&mFlowchart, mHeap);
    auto* actor_mgr = mActorManager;
    bindActors(mFlowchart, EventActorBinder(actor_mgr));
    bindActorActions(mFlowchart, EventActionBinder(actor_mgr));
    bindActorQueries(mFlowchart, EventQueryBinder(actor_mgr));
}

// NON_MATCHING: the flowchart array should only be reloaded if there is at least one binding
long bindActors(evfl::FlowchartContext& context, EventActorBinder binder) {
    u8 any_ok = 0;
    u8 any_failed = 0;

    for (auto it = context.GetObjs().begin(); it != context.GetObjs().end(); ++it) {
        bool ok;
        bool failed;
        auto binder_ = binder;

        ok = false;
        failed = false;

        auto& evfl_bindings = it->GetActBinder().GetBindings();
        for (auto b = evfl_bindings.begin(); b != evfl_bindings.end(); ++b) {
            if (b->IsUsed() && !b->IsInitialized()) {
                binder_.bind(b, b->GetActor());
                (b->IsInitialized() ? ok : failed) = true;
            }
        }

        if (ok)
            any_ok = 1;
        if (failed)
            any_failed = 1;
    }

    return (int(any_failed) << 8) | int(any_ok);
}

long bindActorActions(evfl::FlowchartContext& context, EventActionBinder binder) {
    u8 any_ok = 0;
    u8 any_failed = 0;

    for (auto it = context.GetObjs().begin(); it != context.GetObjs().end(); ++it) {
        bool ok;
        bool failed;
        auto binder_ = binder;

        ok = false;
        failed = false;

        auto& evfl_bindings = it->GetActBinder().GetBindings();
        for (auto b = evfl_bindings.begin(); b != evfl_bindings.end(); ++b) {
            if (!b->IsUsed() || !b->IsInitialized())
                continue;

            const auto* actor = b->GetActor();
            for (auto a = b->GetActions().begin(); a != b->GetActions().end(); ++a) {
                binder_.bind(a, a->res_action, actor, static_cast<ActorBase*>(b->GetUserData()));
                (a->handler ? ok : failed) = true;
            }
        }

        if (ok)
            any_ok = 1;
        if (failed)
            any_failed = 1;
    }

    return (int(any_failed) << 8) | int(any_ok);
}

long bindActorQueries(evfl::FlowchartContext& context, EventQueryBinder binder) {
    u8 any_ok = 0;
    u8 any_failed = 0;

    for (auto it = context.GetObjs().begin(); it != context.GetObjs().end(); ++it) {
        bool ok;
        bool failed;
        auto binder_ = binder;

        ok = false;
        failed = false;

        auto& evfl_bindings = it->GetActBinder().GetBindings();
        for (auto b = evfl_bindings.begin(); b != evfl_bindings.end(); ++b) {
            if (!b->IsUsed() || !b->IsInitialized())
                continue;

            const auto* actor = b->GetActor();
            for (auto q = b->GetQueries().begin(); q != b->GetQueries().end(); ++q) {
                binder_.bind(q, q->res_query, actor, static_cast<ActorBase*>(b->GetUserData()));
                (q->handler ? ok : failed) = true;
            }
        }

        if (ok)
            any_ok = 1;
        if (failed)
            any_failed = 1;
    }

    return (int(any_failed) << 8) | int(any_ok);
}

void EventFlowchart::start_() {
    mFlowchart.Start(&mMetaDataPack);
    mNumCalcFrames = 0;
    mTime = 0;
}

void EventFlowchart::calc_() {
    ++mNumCalcFrames;
    mTime += mFrameRate * VFR::instance()->getDeltaFrame();
}

void EventFlowchart::m16() {}

void EventFlowchart::m17() {}

}  // namespace ksys::evt
