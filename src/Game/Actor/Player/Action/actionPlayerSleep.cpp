#include "Game/Actor/Player/Action/actionPlayerSleep.h"

namespace uking::action {

PlayerSleep::PlayerSleep(const InitArg& arg) : PlayerAction(arg) {}

void PlayerSleep::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->stopMoving();
}

void PlayerSleep::leave_() {}

void PlayerSleep::calc_() {
    getPlayer()->stopMoving();
    getPlayer()->actionCommon();
    setFinished();
}

}  // namespace uking::action
