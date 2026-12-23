#include "Game/Actor/Player/Action/actionPlayerDestinationTurnRefActor.h"
#include "KingSystem/ActorSystem/AS/ASList.h"

namespace uking::action {

PlayerDestinationTurnRefActor::PlayerDestinationTurnRefActor(const InitArg& arg)
    : PlayerAction(arg) {
    _38.reset();
}

void PlayerDestinationTurnRefActor::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerDestinationTurnRefActor::leave_() {}

void PlayerDestinationTurnRefActor::loadParams_() {
    getDynamicParam(&mUniqName_d, "UniqName");
}

void PlayerDestinationTurnRefActor::calc_() {
    if (getPlayer()->setYawMtx(mYaw, -1, -1, -1.0f) && isAnimFinished())
        setFinished();
    getPlayer()->stopMoving();
    getPlayer()->actionCommon();
}

void PlayerDestinationTurnRefActor::updateAnimation() {
    if (mActor->getASList()->getCurrentASName(0, 0) != "DemoWait")
        getPlayer()->switchToAnimSequenceMaybe("DemoWait", true, -1.0f);
}

}  // namespace uking::action
