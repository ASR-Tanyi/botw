#include "Game/Actor/Player/Action/actionPlayerGrabReady.h"
#include "KingSystem/ActorSystem/AS/ASList.h"

namespace uking::action {

PlayerGrabReady::PlayerGrabReady(const InitArg& arg) : PlayerAction(arg) {}

void PlayerGrabReady::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerGrabReady::leave_() {}

void PlayerGrabReady::calc_() {
    if (getPlayer()->_17f0) {
        if (!getPlayer()->getConnectedCalcChild())
            setFailed();
    } else {
        getPlayer()->_17f0 = true;
    }

    if (getPlayer()->getASList()->isFinishedMaybe(0, 0))
        setFinished();
    getPlayer()->actionCommon();
}

}  // namespace uking::action
