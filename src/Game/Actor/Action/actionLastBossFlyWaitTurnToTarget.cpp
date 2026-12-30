#include "Game/Actor/Action/actionLastBossFlyWaitTurnToTarget.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

LastBossFlyWaitTurnToTarget::LastBossFlyWaitTurnToTarget(const InitArg& arg)
    : LastBossFlyWait(arg) {}

LastBossFlyWaitTurnToTarget::~LastBossFlyWaitTurnToTarget() = default;

void LastBossFlyWaitTurnToTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    LastBossFlyWait::enter_(params);
    mRotSpeed.value = mRotSpeed.prev_value = mActor->getAngVelocity().length();
}

void LastBossFlyWaitTurnToTarget::leave_() {
    LastBossFlyWait::leave_();
    if (auto* controller = mActor->getCharacterController())
        controller->setAngularVelocity(sead::Vector3f::zero);
    _f8 = false;
}

void LastBossFlyWaitTurnToTarget::loadParams_() {
    LastBossFlyWait::loadParams_();
    getStaticParam(&mTurnStartDiffAng_s, "TurnStartDiffAng");
    getStaticParam(&mTurnRate_s, "TurnRate");
    getStaticParam(&mTurnASName_s, "TurnASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::action
