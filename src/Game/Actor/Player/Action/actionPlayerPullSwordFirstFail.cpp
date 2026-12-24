#include "Game/Actor/Player/Action/actionPlayerPullSwordFirstFail.h"
#include "KingSystem/ActorSystem/AS/ASList.h"

namespace uking::action {

PlayerPullSwordFirstFail::PlayerPullSwordFirstFail(const InitArg& arg) : PlayerAction(arg) {}

void PlayerPullSwordFirstFail::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->_cf4.set(0x80);
    getPlayer()->stopMoving();
    getPlayer()->actionCommon();
    getPlayer()->_1844.reset(*mFirstFailureWait_s);
}

void PlayerPullSwordFirstFail::leave_() {
    getPlayer()->getASList()->sub_710115C11C();
}

void PlayerPullSwordFirstFail::loadParams_() {
    getStaticParam(&mFirstFailureWait_s, "FirstFailureWait");
}

void PlayerPullSwordFirstFail::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
