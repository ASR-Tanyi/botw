#include "Game/Actor/Player/Action/actionPlayerClimbRest.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

PlayerClimbRest::PlayerClimbRest(const InitArg& arg) : PlayerAction(arg) {}

void PlayerClimbRest::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerClimbRest::leave_() {
    PlayerAction::leave_();
}

void PlayerClimbRest::loadParams_() {
    getStaticParam(&mEnergyClimb_s, "EnergyClimb");
}

void PlayerClimbRest::calc_() {
    PlayerAction::calc_();
}

bool PlayerClimbRest::handleMessage_(const ksys::Message* message) {
    return message->getType() == ksys::MessageType(0x7800005);
}

}  // namespace uking::action
