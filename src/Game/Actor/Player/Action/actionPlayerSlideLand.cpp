#include "Game/Actor/Player/Action/actionPlayerSlideLand.h"
#include "KingSystem/ActorSystem/AS/ASList.h"

namespace uking::action {

PlayerSlideLand::PlayerSlideLand(const InitArg& arg) : PlayerAction(arg) {}

void PlayerSlideLand::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->_cec.set(0x8000000);
    getPlayer()->_cf0.set(0x80);
    getPlayer()->switchToAnimSequenceMaybe("SlideLand", true, -1.0f);
    getPlayer()->setMoveSpeed(getPlayer()->mMoveSpeed.value * 0.5f);
}

void PlayerSlideLand::leave_() {
    getPlayer()->_1c68 = getPlayer()->getFacingYawIdx();
}

void PlayerSlideLand::calc_() {
    getPlayer()->mMoveSpeed.chase(0, 0.04f);
    if (getPlayer()->getASList()->isFinishedMaybe(0, 0)) {
        getPlayer()->_1c68 = getPlayer()->getFacingYawIdx();
        setFinished();
    } else if (getPlayer()->getASList()->checkEvent(
                   2, nullptr, 0, 0, &ksys::as::ASPlayer::checkHoldEventStart, true)) {
        mIsChangeable = true;
    }
    getPlayer()->actionCommon();
}

}  // namespace uking::action
