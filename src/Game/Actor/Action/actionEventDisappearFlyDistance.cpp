#include "Game/Actor/Action/actionEventDisappearFlyDistance.h"
#include "Game/UI/uiUtils.h"

namespace uking::action {

EventDisappearFlyDistance::EventDisappearFlyDistance(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

EventDisappearFlyDistance::~EventDisappearFlyDistance() = default;

bool EventDisappearFlyDistance::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool EventDisappearFlyDistance::oneShot_() {
    ui::minigameScreenHideFlyDistance();
    return true;
}

void EventDisappearFlyDistance::loadParams_() {}

}  // namespace uking::action
