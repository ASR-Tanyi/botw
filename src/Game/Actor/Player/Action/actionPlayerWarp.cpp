#include "Game/Actor/Player/Action/actionPlayerWarp.h"
#include "KingSystem/ActorSystem/AS/ASList.h"

namespace uking::action {

PlayerWarp::PlayerWarp(const InitArg& arg) : PlayerAction(arg) {}

void PlayerWarp::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->switchToAnimSequenceMaybe("Warp", true, -1.0f);
    getPlayer()->stopMoving();
}

void PlayerWarp::leave_() {}

void PlayerWarp::calc_() {
    getPlayer()->stopMoving();
    getPlayer()->actionCommon();
    if (getPlayer()->getASList()->isFinishedMaybe(0, 0))
        setFinished();
}

}  // namespace uking::action
