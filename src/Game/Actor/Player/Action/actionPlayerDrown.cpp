#include "Game/Actor/Player/Action/actionPlayerDrown.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerDrown::PlayerDrown(const InitArg& arg) : PlayerAction(arg) {}

void PlayerDrown::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerDrown::leave_() {
    if (auto* controller = getPlayer()->getCharacterController()) {
        controller->sub_7100F6059C();
        controller->setGravityFactor(1.0f);
    }
    getPlayer()->_c48.reset(0x400000);
    getPlayer()->_d18 = -1;
}

void PlayerDrown::loadParams_() {}

void PlayerDrown::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
