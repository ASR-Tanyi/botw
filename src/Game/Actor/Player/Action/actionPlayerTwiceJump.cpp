#include "Game/Actor/Player/Action/actionPlayerTwiceJump.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerTwiceJump::PlayerTwiceJump(const InitArg& arg) : PlayerFall(arg) {}

void PlayerTwiceJump::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerFall::enter_(params);
    getPlayer()->_cec.set(0x10000000);
    getPlayer()->_cec.set(2);
    getPlayer()->_cf4.set(0x20000);
    getPlayer()->_cf0.set(4);
    if (auto* controller = getPlayer()->getCharacterController()) {
        controller->sub_7100F5EF08(true);
        controller->sub_7100F62B70(*mJumpHeight_s * getPlayer()->getStatusEffectSpeedImpl());
    }
    getPlayer()->_1ec0.reset(4.0f);
}

void PlayerTwiceJump::leave_() {}

void PlayerTwiceJump::loadParams_() {
    PlayerFall::loadParams_();
    getStaticParam(&mJumpHeight_s, "JumpHeight");
}

void PlayerTwiceJump::calc_() {
    PlayerFall::calc_();
}

bool PlayerTwiceJump::isFinished() const {
    return getPlayer()->isSurfingOnGround();
}

}  // namespace uking::action
