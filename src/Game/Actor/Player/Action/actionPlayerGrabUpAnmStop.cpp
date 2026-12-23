#include "Game/Actor/Player/Action/actionPlayerGrabUpAnmStop.h"

namespace uking::action {

PlayerGrabUpAnmStop::PlayerGrabUpAnmStop(const InitArg& arg) : PlayerAction(arg) {}

void PlayerGrabUpAnmStop::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->_cec.set(1);
}

void PlayerGrabUpAnmStop::leave_() {}

void PlayerGrabUpAnmStop::calc_() {
    getPlayer()->stopMoving();
    getPlayer()->actionCommon();
}

}  // namespace uking::action
