#include "Game/Actor/Player/Action/actionPlayerTalk.h"

namespace uking::action {

PlayerTalk::PlayerTalk(const InitArg& arg) : PlayerAction(arg) {}

PlayerTalk::~PlayerTalk() = default;

bool PlayerTalk::init_(sead::Heap* heap) {
    return PlayerAction::init_(heap);
}

void PlayerTalk::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerTalk::leave_() {
    if (!getPlayer()->isRidingHorse())
        getPlayer()->stopUpperBodyAS(true);
    if (getPlayer()->isRidingHorse())
        getPlayer()->sub_710086FAB0();
}

void PlayerTalk::loadParams_() {
    getDynamicParam(&mGreetingType_d, "GreetingType");
}

void PlayerTalk::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
