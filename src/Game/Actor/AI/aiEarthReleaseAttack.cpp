#include "Game/Actor/AI/aiEarthReleaseAttack.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EarthReleaseAttack::EarthReleaseAttack(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

void EarthReleaseAttack::changeToPriorAction() {
    ksys::act::ai::InlineParamPack params;
    params.addPointer(&mEarthReleaseActorHandle, "IgniteHandle", ksys::AIDefParamType(10), -1);
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("先行動", &params);
}

EarthReleaseAttack::~EarthReleaseAttack() = default;

bool EarthReleaseAttack::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void EarthReleaseAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    requestCreateEarthReleaseActor();
    changeToPriorAction();
}

void EarthReleaseAttack::leave_() {
    mEarthReleaseActorHandle.deleteProc();
}

void EarthReleaseAttack::loadParams_() {
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mEnlargeTime_s, "EnlargeTime");
    getStaticParam(&mRange_s, "Range");
    getStaticParam(&mScale_s, "Scale");
    getStaticParam(&mUseAfterAction_s, "UseAfterAction");
    getStaticParam(&mEarthReleaseActorName_s, "EarthReleaseActorName");
    getStaticParam(&mEarthReleasePartsName_s, "EarthReleasePartsName");
}

}  // namespace uking::ai
