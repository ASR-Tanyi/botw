#include "Game/Actor/AI/aiLynelLineMoveAttack.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

LynelLineMoveAttack::LynelLineMoveAttack(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LynelLineMoveAttack::~LynelLineMoveAttack() = default;

bool LynelLineMoveAttack::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void LynelLineMoveAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void LynelLineMoveAttack::changeToAttack() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    params.addVec3(*mTargetVel_d, "TargetVel", -1);
    changeChild("攻撃", &params);
}

void LynelLineMoveAttack::changeToPrepareChild() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    params.addVec3(*mTargetVel_d, "TargetVel", -1);
    changeChild("準備", &params);
}

void LynelLineMoveAttack::leave_() {
    ksys::act::ai::Ai::leave_();
}

void LynelLineMoveAttack::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mGoalRadius_s, "GoalRadius");
    getDynamicParam(&mIsSkipPrepare_d, "IsSkipPrepare");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetVel_d, "TargetVel");
}

bool LynelLineMoveAttack::isFinished() const {
    return isCurrentChild("攻撃") && getCurrentChild()->isFinished();
}

bool LynelLineMoveAttack::isFailed() const {
    return mFlags.isOn(Flag::Failed) || getCurrentChild()->isFailed();
}

}  // namespace uking::ai
