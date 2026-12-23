#include "Game/Actor/Player/Action/actionPlayerIceBlockRemove.h"

namespace uking::action {

PlayerIceBlockRemove::PlayerIceBlockRemove(const InitArg& arg) : PlayerAction(arg) {}

void PlayerIceBlockRemove::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerIceBlockRemove::leave_() {}

void PlayerIceBlockRemove::calc_() {
    getPlayer()->actionCommon();
    setFinished();
}

}  // namespace uking::action
