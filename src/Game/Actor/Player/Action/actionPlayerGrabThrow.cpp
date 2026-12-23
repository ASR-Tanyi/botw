#include "Game/Actor/Player/Action/actionPlayerGrabThrow.h"
#include "KingSystem/ActorSystem/AS/ASList.h"

namespace uking::action {

PlayerGrabThrow::PlayerGrabThrow(const InitArg& arg) : PlayerAction(arg) {}

void PlayerGrabThrow::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerGrabThrow::leave_() {
    if (getPlayer()->isPlayingGrabThrowAS())
        getPlayer()->stopUpperBodyAS(true);
    getPlayer()->_c44.reset(0x100);
}

void PlayerGrabThrow::loadParams_() {
    getStaticParam(&mOverThrowSpeedYB_s, "OverThrowSpeedYB");
    getStaticParam(&mOverThrowSpeedFB_s, "OverThrowSpeedFB");
    getStaticParam(&mOverThrowSpeedYL_s, "OverThrowSpeedYL");
    getStaticParam(&mOverThrowSpeedFL_s, "OverThrowSpeedFL");
    getStaticParam(&mOverThrowInertiaRate_s, "OverThrowInertiaRate");
}

void PlayerGrabThrow::calc_() {
    getPlayer()->mMoveSpeed.chase(0, 0.03f);
    if (getPlayer()->getASList()->checkEvent(0x47, nullptr, 0, 0,
                                             &ksys::as::ASPlayer::checkTriggerEvent, true)) {
        throwObjectMaybe();
        getPlayer()->_cec.reset(0x20);
    }
    checkASFinishedOrHoldEvent();
    getPlayer()->actionCommon();
}

}  // namespace uking::action
