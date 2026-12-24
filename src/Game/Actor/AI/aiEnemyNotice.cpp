#include "Game/Actor/AI/aiEnemyNotice.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyNotice::EnemyNotice(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

void EnemyNotice::enter_(ksys::act::ai::InlineParamPack* params) {
    if (act::isPosInMtxFrontConeHorizontal(*mTargetPos_d, mActor->getMtx(), *mTurnStartAngle_s)) {
        ksys::act::ai::InlineParamPack child_params;
        child_params.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("追跡", &child_params);
    } else {
        ksys::act::ai::InlineParamPack child_params;
        child_params.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("ターン", &child_params);
    }
}

void EnemyNotice::leave_() {
    clearBoneControlLookAt(mActor);
}

void EnemyNotice::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mTurnStartAngle_s, "TurnStartAngle");
}

}  // namespace uking::ai
