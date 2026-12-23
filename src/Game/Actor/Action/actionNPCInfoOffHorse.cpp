#include "Game/Actor/Action/actionNPCInfoOffHorse.h"
#include "Game/UI/uiUtils.h"

namespace uking::action {

NPCInfoOffHorse::NPCInfoOffHorse(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCInfoOffHorse::~NPCInfoOffHorse() = default;

bool NPCInfoOffHorse::oneShot_() {
    if (!ui::isShopHorseScreenOpen())
        return false;

    ui::closeShopHorseScreen();
    return true;
}

bool NPCInfoOffHorse::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void NPCInfoOffHorse::loadParams_() {}

}  // namespace uking::action
