#include "Game/Actor/Action/actionNPCEndHorseReception.h"
#include "Game/UI/uiUtils.h"

namespace uking::action {

NPCEndHorseReception::NPCEndHorseReception(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCEndHorseReception::~NPCEndHorseReception() = default;

bool NPCEndHorseReception::oneShot_() {
    if (!ui::isShopHorseScreenOpen())
        return false;

    ui::closeShopHorseScreen();
    return true;
}

}  // namespace uking::action
