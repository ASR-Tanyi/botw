#include "Game/Actor/Player/Action/actionPlayerLadderDownStart.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

PlayerLadderDownStart::PlayerLadderDownStart(const InitArg& arg) : PlayerAction(arg) {}

void PlayerLadderDownStart::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerLadderDownStart::leave_() {
    if (auto* controller = getPlayer()->getCharacterController())
        controller->disableContactLayer(ksys::phys::ContactLayer::EntityGround);
    getPlayer()->_1c70 = sead::Mathf::cHalfRoundIdx;
    getPlayer()->_d1c = true;
    getPlayer()->_1c84 = getPlayer()->_1c84 + sead::Mathf::cHalfRoundIdx;
    ksys::util::moveByAngleMaybe(&getPlayer()->_22f4, getPlayer()->_1c84.idx,
                                 act::cLadderOffsetMaybe);
}

void PlayerLadderDownStart::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
