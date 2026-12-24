#include "Game/Actor/Player/Action/actionPlayerSuperBlow.h"

namespace uking::action {

PlayerSuperBlow::PlayerSuperBlow(const InitArg& arg) : PlayerAction(arg) {}

void PlayerSuperBlow::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerSuperBlow::leave_() {}

void PlayerSuperBlow::loadParams_() {
    getStaticParam(&mInitSpeed_s, "InitSpeed");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mDecSpeed_s, "DecSpeed");
    getStaticParam(&mNoRagdollTime_s, "NoRagdollTime");
}

void PlayerSuperBlow::calc_() {
    if (!(getPlayer()->_1844.value <= sead::Mathf::epsilon()))
        getPlayer()->_1844.update();
    else
        setFinished();
    getPlayer()->mMoveSpeed.chase(0, *mDecSpeed_s);
    getPlayer()->actionCommon();
}

}  // namespace uking::action
