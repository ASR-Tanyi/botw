#include "Game/Actor/Player/Action/actionPlayerHorseGetOffInDemo.h"

namespace uking::action {

PlayerHorseGetOffInDemo::PlayerHorseGetOffInDemo(const InitArg& arg) : PlayerAction(arg) {}

void PlayerHorseGetOffInDemo::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerHorseGetOffInDemo::leave_() {}

void PlayerHorseGetOffInDemo::calc_() {
    getPlayer()->actionCommon();
    setFinished();
}

}  // namespace uking::action
