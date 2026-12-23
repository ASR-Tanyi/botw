#include "Game/Actor/Player/Action/actionPlayerDestinationTurnStarter.h"
#include "KingSystem/ActorSystem/AS/ASList.h"

namespace uking::action {

PlayerDestinationTurnStarter::PlayerDestinationTurnStarter(const InitArg& arg) : PlayerAction(arg) {
    _28.reset();
}

PlayerDestinationTurnStarter::~PlayerDestinationTurnStarter() = default;

bool PlayerDestinationTurnStarter::init_(sead::Heap* heap) {
    return PlayerAction::init_(heap);
}

void PlayerDestinationTurnStarter::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerDestinationTurnStarter::leave_() {}

void PlayerDestinationTurnStarter::loadParams_() {}

void PlayerDestinationTurnStarter::calc_() {
    if (getPlayer()->setYawMtx(mYaw, -1, -1, -1.0f) && isAnimFinished())
        setFinished();
    getPlayer()->stopMoving();
    getPlayer()->actionCommon();
}

void PlayerDestinationTurnStarter::updateAnimation() {
    if (mActor->getASList()->getCurrentASName(0, 0) != "DemoWait")
        getPlayer()->switchToAnimSequenceMaybe("DemoWait", true, -1.0f);
}

}  // namespace uking::action
