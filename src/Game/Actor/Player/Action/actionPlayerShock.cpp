#include "Game/Actor/Player/Action/actionPlayerShock.h"

namespace uking::action {

PlayerShock::PlayerShock(const InitArg& arg) : PlayerAction(arg) {}

void PlayerShock::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->switchToAnimSequenceMaybe("DamageShock", true, -1.0f);
    getPlayer()->stopMoving();
    getPlayer()->putAwayCurrentEquipment(false, false);
}

void PlayerShock::leave_() {}

void PlayerShock::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
