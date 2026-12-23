#include "Game/Actor/Player/Action/actionPlayerBeetleSubject.h"

namespace uking::action {

PlayerBeetleSubject::PlayerBeetleSubject(const InitArg& arg) : PlayerAction(arg) {}

void PlayerBeetleSubject::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->_cf0.set(0x100000);
    getPlayer()->_cec.set(1);
    getPlayer()->_cec.set(0x10000000);
    getPlayer()->_cec.set(0x8000000);
    getPlayer()->_cf0.set(4);
    getPlayer()->stopMoving();
    getPlayer()->playUpperBodyAS("HookshotWait", false, -1.0f);
    getPlayer()->updateAttentionMoveAS();
    getPlayer()->_17f0 = false;
}

void PlayerBeetleSubject::leave_() {
    getPlayer()->_c40.reset(0x800);
}

void PlayerBeetleSubject::loadParams_() {
    getStaticParam(&mAimRange_s, "AimRange");
}

void PlayerBeetleSubject::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
