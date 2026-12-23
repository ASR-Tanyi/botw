#include "Game/Actor/Player/Action/actionPlayerAtnWait.h"
#include "KingSystem/ActorSystem/AS/ASList.h"

namespace uking::action {

PlayerAtnWait::PlayerAtnWait(const InitArg& arg) : PlayerAction(arg) {}

void PlayerAtnWait::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerAtnWait::leave_() {
    if (getPlayer()->getASList()->getCurrentASName(1, 1) == "WaitAttentionUpper")
        getPlayer()->stopUpperBodyAS(true);
    getPlayer()->stopSlot0Layer1AS(-1.0f);
}

void PlayerAtnWait::loadParams_() {
    getStaticParam(&mAtnTurnDiffAng_s, "AtnTurnDiffAng");
}

void PlayerAtnWait::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
