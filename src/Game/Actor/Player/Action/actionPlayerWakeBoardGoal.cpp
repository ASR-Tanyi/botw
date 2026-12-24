#include "Game/Actor/Player/Action/actionPlayerWakeBoardGoal.h"
#include "KingSystem/ActorSystem/AS/ASList.h"

namespace uking::action {

PlayerWakeBoardGoal::PlayerWakeBoardGoal(const InitArg& arg) : PlayerAction(arg) {}

void PlayerWakeBoardGoal::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->_cf0.set(0x800000);
    getPlayer()->_cec.set(0x20000);
    getPlayer()->getASList()->sub_710115BC28(mASName_d.cstr(), -1.0f);
}

void PlayerWakeBoardGoal::leave_() {
    PlayerAction::leave_();
}

void PlayerWakeBoardGoal::loadParams_() {
    getDynamicParam(&mASName_d, "ASName");
}

void PlayerWakeBoardGoal::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
