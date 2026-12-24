#include "Game/Actor/Player/Action/actionPlayerSuperJump.h"
#include "KingSystem/ActorSystem/actChemical.h"

namespace uking::action {

PlayerSuperJump::PlayerSuperJump(const InitArg& arg) : PlayerAction(arg) {}

void PlayerSuperJump::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerSuperJump::leave_() {
    auto* paraglider = sead::DynamicCast<ksys::act::Actor>(
        getPlayer()->mParagliderLinkMaybe.getProc(nullptr, nullptr));
    if (paraglider)
        paraglider->sleep(ksys::act::BaseProc::SleepWakeReason::_0);
    getPlayer()->getChemicalStuff()->set14c(1.0f);
}

void PlayerSuperJump::loadParams_() {
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mWindScale_s, "WindScale");
}

void PlayerSuperJump::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
