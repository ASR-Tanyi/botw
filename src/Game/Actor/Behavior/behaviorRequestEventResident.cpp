#include "Game/Actor/Behavior/behaviorRequestEventResident.h"

namespace uking::behavior {

RequestEventResident::RequestEventResident(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

RequestEventResident::~RequestEventResident() = default;

bool RequestEventResident::init_(sead::Heap* heap) {
    return true;
}

void RequestEventResident::enter() {
    auto* actor = mActor;
    mEvent.initWithName(actor, mEventName_s, mEntryPointName_s);
    mEvent.loadEvent();
    mEvent.sendMessageToEventMgrActor(actor);
}

void RequestEventResident::calc() {}

void RequestEventResident::leave() {
    mEvent.unloadEvent();
}

void RequestEventResident::loadParams() {
    getStaticParam(&mEventName_s, "EventName");
    getStaticParam(&mEntryPointName_s, "EntryPointName");
}

}  // namespace uking::behavior
