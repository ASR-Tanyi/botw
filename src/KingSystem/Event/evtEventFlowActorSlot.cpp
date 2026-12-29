#include "KingSystem/Event/evtEventFlowActorSlot.h"
#include "Game/Actor/actNPC.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/Resource/Actor/resResourceActorLink.h"

namespace ksys::evt {

EventFlowActorSlot::EventFlowActorSlot() = default;

EventFlowActorSlot::~EventFlowActorSlot() {}

void EventFlowActorSlot::assignToActor(act::Actor* actor) {
    mIsUsed = true;
    mActor = actor;
    mAppendUniqueNameToEntryPointName = act::InfoData::instance()->hasTag(
        actor->getName().cstr(), act::tags::AppendUniqueNameToEntryPointName);
    if (mAppendUniqueNameToEntryPointName && !mActor->getUniqueName())
        mAppendUniqueNameToEntryPointName = false;
}

void EventFlowActorSlot::getSetName(sead::BufferedSafeString* name) const {
    name->copy(mActor->getParam()->getRes().mActorLink->getUsers().getAISchedule());

    if (auto* npc = sead::DynamicCast<uking::act::NPCBase>(mActor)) {
        const sead::SafeString suffix = npc->get9d8();
        if (!suffix.isEmpty()) {
            name->append("-");
            name->append(suffix);
        }
    }

    if (mAppendUniqueNameToEntryPointName) {
        name->append("-");
        name->append(mActor->getUniqueName());
    }
}

void EventFlowActorSlot::release() {
    mIsUsed = false;
    mSet = nullptr;
}

void EventFlowActorSlot::setSet(EventFlowSet* set) {
    mSet = set;
}

}  // namespace ksys::evt
