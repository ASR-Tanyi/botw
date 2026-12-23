#include "Game/Actor/Player/Action/actionPlayerDiveMove.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerDiveMove::PlayerDiveMove(const InitArg& arg) : PlayerAction(arg) {}

void PlayerDiveMove::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->_cec.set(0x400);
    getPlayer()->_cf0.set(0x2000);
    getPlayer()->_cf4.set(0x2000000);
    getPlayer()->switchToAnimSequenceMaybe("SwimWait", true, -1.0f);
    if (auto* controller = mActor->getCharacterController())
        controller->getFlags118().set(0x20008);
    mState = 0;
}

void PlayerDiveMove::leave_() {
    if (auto* controller = mActor->getCharacterController())
        controller->getFlags118().reset(0x20008);
}

void PlayerDiveMove::loadParams_() {
    getStaticParam(&mAnmDrivenDist_s, "AnmDrivenDist");
    getStaticParam(&mFinishDist_s, "FinishDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void PlayerDiveMove::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
