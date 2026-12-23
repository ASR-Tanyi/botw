#include "Game/Actor/Player/Action/actionPlayerLand.h"

namespace uking::action {

PlayerLand::PlayerLand(const InitArg& arg) : PlayerAction(arg) {}

void PlayerLand::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerLand::leave_() {
    if (getPlayer()->isParagliderOut()) {
        auto* paraglider = sead::DynamicCast<ksys::act::Actor>(
            getPlayer()->mParagliderLinkMaybe.getProc(nullptr, nullptr));
        if (paraglider)
            paraglider->sleep(ksys::act::BaseProc::SleepWakeReason::_0);
    }
}

void PlayerLand::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
