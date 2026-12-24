#include "Game/Actor/Action/actionNPCReceiveHorse.h"
#include "Game/Actor/actHorseMgr.h"

namespace uking::action {

NPCReceiveHorse::NPCReceiveHorse(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCReceiveHorse::~NPCReceiveHorse() = default;

bool NPCReceiveHorse::oneShot_() {
    act::HorseMgr::instance()->deleteActiveHorse();
    return true;
}

}  // namespace uking::action
