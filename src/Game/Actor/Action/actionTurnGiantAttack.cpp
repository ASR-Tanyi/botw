#include "Game/Actor/Action/actionTurnGiantAttack.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

TurnGiantAttack::TurnGiantAttack(const InitArg& arg) : ksys::act::ai::Action(arg) {}

TurnGiantAttack::~TurnGiantAttack() = default;

bool TurnGiantAttack::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void TurnGiantAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    if (mRotBaseBoneName_s.isEmpty())
        return;
    mBoneRotationHandle.setName(mRotBaseBoneName_s);
    mBoneRotationHandle.setAxesMaybe(false, true, false);
}

void TurnGiantAttack::leave_() {
    if (mRotBaseBoneName_s.isEmpty())
        return;
    mActor->removeBoneHandle(&mBoneRotationHandle);
}

void TurnGiantAttack::loadParams_() {
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mStopSpeedRatio_s, "StopSpeedRatio");
    getStaticParam(&mStopRotSpeedRatio_s, "StopRotSpeedRatio");
    getStaticParam(&mRotBaseBoneName_s, "RotBaseBoneName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void TurnGiantAttack::calc_() {
    updateBoneAnchorOrDampVelocity();
}

}  // namespace uking::action
