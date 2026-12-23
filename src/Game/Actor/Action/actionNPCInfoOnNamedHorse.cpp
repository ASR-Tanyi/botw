#include "Game/Actor/Action/actionNPCInfoOnNamedHorse.h"
#include "Game/UI/uiUtils.h"

namespace uking::action {

NPCInfoOnNamedHorse::NPCInfoOnNamedHorse(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCInfoOnNamedHorse::~NPCInfoOnNamedHorse() = default;

bool NPCInfoOnNamedHorse::oneShot_() {
    if (ui::isShopHorseScreenOpen())
        return false;

    ui::openShopHorseInfoOnNamedHorse();
    return true;
}

bool NPCInfoOnNamedHorse::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void NPCInfoOnNamedHorse::loadParams_() {}

}  // namespace uking::action
