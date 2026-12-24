#include "Game/Actor/AI/aiEnemyFindShootable.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyFindShootable::EnemyFindShootable(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool EnemyFindShootable::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void EnemyFindShootable::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void EnemyFindShootable::changeToActionChild() {
    ksys::act::ai::InlineParamPack params;
    params.addActor(*mTargetActor_d, "ShootItem", -1);
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("アクション", &params);
}

void EnemyFindShootable::leave_() {
    if (mActor->getConnectedCalcChild())
        mActor->resetConnectedCalcChild(false);
    clearBoneControlLookAt(mActor);
}

void EnemyFindShootable::loadParams_() {
    getDynamicParam(&mTargetActor_d, "TargetActor");
    getStaticParam(&mAttOffset_s, "AttOffset");
    getStaticParam(&mCanGrabHeavy_s, "CanGrabHeavy");
    getStaticParam(&mGrabCheckRadius_s, "GrabCheckRadius");
    getStaticParam(&mChaseItemDist_s, "ChaseItemDist");
    getStaticParam(&mChaseItemSpeed_s, "ChaseItemSpeed");
}

}  // namespace uking::ai
