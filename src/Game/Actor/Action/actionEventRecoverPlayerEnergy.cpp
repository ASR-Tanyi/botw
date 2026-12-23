#include "Game/Actor/Action/actionEventRecoverPlayerEnergy.h"
#include "Game/Actor/Player/actPlayerInfo.h"

namespace uking::action {

EventRecoverPlayerEnergy::EventRecoverPlayerEnergy(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

EventRecoverPlayerEnergy::~EventRecoverPlayerEnergy() = default;

bool EventRecoverPlayerEnergy::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool EventRecoverPlayerEnergy::oneShot_() {
    if (auto* info = act::PlayerInfo::instance())
        info->recoverStamina();
    return true;
}

void EventRecoverPlayerEnergy::loadParams_() {}

}  // namespace uking::action
