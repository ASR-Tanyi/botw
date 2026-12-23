#include "Game/Actor/Player/Action/actionPlayerGrabPut.h"

namespace uking::action {

PlayerGrabPut::PlayerGrabPut(const InitArg& arg) : PlayerAction(arg) {}

void PlayerGrabPut::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerGrabPut::leave_() {
    getPlayer()->_14c0 = false;
    getPlayer()->stopSlot0Layer1AS(-1.0f);
}

void PlayerGrabPut::loadParams_() {
    getStaticParam(&mPutStartFrmae_s, "PutStartFrmae");
}

void PlayerGrabPut::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
