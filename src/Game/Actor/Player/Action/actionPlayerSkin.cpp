#include "Game/Actor/Player/Action/actionPlayerSkin.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerSkin::PlayerSkin(const InitArg& arg) : PlayerAction(arg) {}

void PlayerSkin::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->_cec.set(1);
    getPlayer()->_1844.reset(*mWaitTime_s);
    const f32 time = sead::Mathf::min(*mWaitTime_s, 5.0f);
    getPlayer()->_1850.reset(time);
    getPlayer()->_17f0 = false;
    getPlayer()->switchToAnimSequenceMaybe("SquatWait", true, -1.0f);
    getPlayer()->stopMoving();
    if (auto* controller = getPlayer()->getCharacterController())
        controller->changeFormMaybe(getPlayer()->_1cd8);
}

void PlayerSkin::leave_() {
    if (auto* controller = getPlayer()->getCharacterController())
        controller->changeFormMaybe(getPlayer()->_1cd4);
}

void PlayerSkin::loadParams_() {
    getStaticParam(&mWaitTime_s, "WaitTime");
}

void PlayerSkin::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
