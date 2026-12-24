#include "Game/Actor/Player/Action/actionPlayerLaunch.h"
#include "KingSystem/ActorSystem/AS/ASList.h"

namespace uking::action {

PlayerLaunch::PlayerLaunch(const InitArg& arg) : PlayerAction(arg) {}

void PlayerLaunch::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerLaunch::leave_() {}

void PlayerLaunch::loadParams_() {
    getStaticParam(&mInitSpeed_s, "InitSpeed");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mAddLinearImpulse_s, "AddLinearImpulse");
    getStaticParam(&mAddRollImpulse_s, "AddRollImpulse");
    getStaticParam(&mNoRagdollTime_s, "NoRagdollTime");
    getStaticParam(&mDamage_s, "Damage");
    getDynamicParam(&mBasePos_d, "BasePos");
}

void PlayerLaunch::calc_() {
    if (!getPlayer()->stillAliveImpl())
        event::callPlayerGameOverDemo(getPlayer());

    if (!(getPlayer()->_1844.value <= sead::Mathf::epsilon())) {
        getPlayer()->_1844.update();
    } else if (getPlayer()->getASList()->checkEvent(0x23, nullptr, 0, 0,
                                                    &ksys::as::ASPlayer::checkHoldEvent, true)) {
        setFinished();
    }
    getPlayer()->actionCommon();
}

}  // namespace uking::action
