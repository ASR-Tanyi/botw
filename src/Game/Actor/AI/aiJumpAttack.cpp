#include "Game/Actor/AI/aiJumpAttack.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

JumpAttack::JumpAttack(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

void JumpAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void JumpAttack::leave_() {
    ksys::act::ai::Ai::leave_();
}

void JumpAttack::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("攻撃")) {
            setFinished();
        } else {
            ksys::act::ai::InlineParamPack params;
            params.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("攻撃", &params);
        }
    }
    getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
}

void JumpAttack::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool JumpAttack::isFinished() const {
    return mFlags.isOn(Flag::Finished) ||
           (isCurrentChild("攻撃") && getCurrentChild()->isFinished());
}

}  // namespace uking::ai
