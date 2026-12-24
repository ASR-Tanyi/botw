#include "Game/Actor/Player/Action/actionPlayerSubjectWait.h"

namespace uking::action {

PlayerSubjectWait::PlayerSubjectWait(const InitArg& arg) : PlayerAction(arg) {}

void PlayerSubjectWait::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerSubjectWait::leave_() {
    getPlayer()->_c44.reset(0x8000);
    getPlayer()->_1c68 = getPlayer()->getFacingYawIdx();
    if (!getPlayer()->_d11)
        getPlayer()->stopUpperBodyAS(true);
}

void PlayerSubjectWait::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
