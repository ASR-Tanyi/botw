#include "Game/Actor/Player/Action/actionPlayerDoorPullOpen.h"
#include "KingSystem/ActorSystem/AS/ASList.h"

namespace uking::action {

PlayerDoorPullOpen::PlayerDoorPullOpen(const InitArg& arg) : PlayerAction(arg) {}

void PlayerDoorPullOpen::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->switchToAnimSequenceMaybe("DoorPullOpen", true, -1.0f);
    getPlayer()->stopMoving();
}

void PlayerDoorPullOpen::leave_() {}

void PlayerDoorPullOpen::calc_() {
    getPlayer()->stopMoving();
    getPlayer()->actionCommon();
    if (mActor->getASList()->isFinishedMaybe(0, 0))
        setFinished();
}

}  // namespace uking::action
