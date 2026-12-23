#include "Game/Actor/Player/Action/actionPlayerIceGrabReady.h"

namespace uking::action {

PlayerIceGrabReady::PlayerIceGrabReady(const InitArg& arg) : PlayerAction(arg) {}

void PlayerIceGrabReady::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerIceGrabReady::leave_() {}

void PlayerIceGrabReady::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
