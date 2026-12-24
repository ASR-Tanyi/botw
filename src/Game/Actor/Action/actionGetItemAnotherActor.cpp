#include "Game/Actor/Action/actionGetItemAnotherActor.h"
#include "Game/Actor/actActorUtil.h"

namespace uking::action {

GetItemAnotherActor::GetItemAnotherActor(const InitArg& arg) : ksys::act::ai::Action(arg) {}

GetItemAnotherActor::~GetItemAnotherActor() = default;

bool GetItemAnotherActor::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void GetItemAnotherActor::enter_(ksys::act::ai::InlineParamPack* params) {
    startGetItemDemo(mGetActorName_d);
    mFlags.set(Flag::Changeable);
}

void GetItemAnotherActor::leave_() {
    ksys::act::ai::Action::leave_();
}

void GetItemAnotherActor::startGetItemDemo(const sead::SafeString& name) {
    const bool can_get_pouch = act::actorHasTagCanGetPouch(name);
    act::triggerGetAnotherItemDemo(mActor, name, can_get_pouch, false, nullptr);
}

void GetItemAnotherActor::loadParams_() {
    getDynamicParam(&mGetActorName_d, "GetActorName");
    getAITreeVariable(&mGetNumLeft_a, "GetNumLeft");
}

void GetItemAnotherActor::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
