#include "Game/Actor/AI/aiGuardianMiniBeamAttackMove.h"
#include "Game/Actor/AI/aiActorUtil.h"

namespace uking::ai {

GuardianMiniBeamAttackMove::GuardianMiniBeamAttackMove(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

GuardianMiniBeamAttackMove::~GuardianMiniBeamAttackMove() = default;

void GuardianMiniBeamAttackMove::enter_(ksys::act::ai::InlineParamPack* params) {
    initBeamAnglesAndChangeToMoveChild();
}

void GuardianMiniBeamAttackMove::leave_() {
    mAttackActorHandle.deleteProc();
    clearBoneControlLookAnglesMaybe(mActor);
}

void GuardianMiniBeamAttackMove::loadParams_() {
    getStaticParam(&mMoveTime_s, "MoveTime");
    getStaticParam(&mAttackInterval_s, "AttackInterval");
    getStaticParam(&mBeamSpeed_s, "BeamSpeed");
    getStaticParam(&mBaseNode_s, "BaseNode");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mTargetDistOffset_s, "TargetDistOffset");
}

}  // namespace uking::ai
