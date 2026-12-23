#include "Game/Actor/Action/actionNPCInfoOnHorse.h"
#include "Game/UI/uiUtils.h"

namespace uking::action {

NPCInfoOnHorse::NPCInfoOnHorse(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCInfoOnHorse::~NPCInfoOnHorse() = default;

bool NPCInfoOnHorse::oneShot_() {
    if (ui::isShopHorseScreenOpen())
        return false;

    ui::openShopHorseInfoOnHorse();
    return true;
}

bool NPCInfoOnHorse::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void NPCInfoOnHorse::loadParams_() {}

}  // namespace uking::action
