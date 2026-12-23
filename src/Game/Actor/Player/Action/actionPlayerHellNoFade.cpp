#include "Game/Actor/Player/Action/actionPlayerHellNoFade.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerHellNoFade::PlayerHellNoFade(const InitArg& arg) : PlayerAction(arg) {}

void PlayerHellNoFade::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerHellNoFade::leave_() {
    auto* player = getPlayer();
    player->getASList()->callPlayer(0, 0, &ksys::as::ASPlayer::setRateMaybe, 1.0f);
    player->getASList()->callPlayer(1, 0, &ksys::as::ASPlayer::setRateMaybe, 1.0f);
    getPlayer()->_c48.reset(0x80000);
    if (auto* controller = getPlayer()->getCharacterController()) {
        controller->setGravityFactor(1.0f);
        controller->sub_7100F63388(false, -1);
        controller->sub_7100F5F458(ksys::phys::CharacterState::OnGround);
    }
}

void PlayerHellNoFade::loadParams_() {
    getStaticParam(&mCleaningTime_s, "CleaningTime");
}

void PlayerHellNoFade::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
