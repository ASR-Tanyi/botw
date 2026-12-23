#include "Game/Actor/Player/Action/actionPlayerControl.h"

namespace uking::action {

PlayerControl::PlayerControl(const InitArg& arg) : PlayerAction(arg) {}

void PlayerControl::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->_cec.set(0x2000000);
    getPlayer()->_cec.set(1);
    getPlayer()->stopMoving();
    getPlayer()->switchToAnimSequenceMaybe("DemoWait", true, -1.0f);
}

void PlayerControl::leave_() {}

void PlayerControl::calc_() {
    getPlayer()->stopMoving();
    getPlayer()->actionCommon();
}

}  // namespace uking::action
