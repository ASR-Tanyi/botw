#include "Game/Actor/Player/Action/actionPlayerGrabWait.h"

namespace uking::action {

PlayerGrabWait::PlayerGrabWait(const InitArg& arg) : PlayerAction(arg) {}

void PlayerGrabWait::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->_cec.set(1);
    getPlayer()->_cf0.set(4);
    getPlayer()->_cec.set(0x8000000);
}

void PlayerGrabWait::leave_() {}

void PlayerGrabWait::calc_() {
    getPlayer()->stopMoving();
    getPlayer()->actionCommon();
}

}  // namespace uking::action
