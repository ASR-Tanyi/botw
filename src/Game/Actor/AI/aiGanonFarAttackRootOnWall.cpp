#include "Game/Actor/AI/aiGanonFarAttackRootOnWall.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

GanonFarAttackRootOnWall::GanonFarAttackRootOnWall(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

GanonFarAttackRootOnWall::~GanonFarAttackRootOnWall() = default;

bool GanonFarAttackRootOnWall::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void GanonFarAttackRootOnWall::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void GanonFarAttackRootOnWall::changeToLightningStrike() {
    mPrevAttack = 5;
    mPillarCount = mPillarCount + 1;
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    params.addVec3(*mViewPos_d, "ViewPos", -1);
    changeChild("落雷", &params);
}

void GanonFarAttackRootOnWall::leave_() {
    notifyIronPileParts();
}

void GanonFarAttackRootOnWall::loadParams_() {
    getStaticParam(&mPillarMax_s, "PillarMax");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mViewPos_d, "ViewPos");
}

void GanonFarAttackRootOnWall::changeToThrowSpearChild() {
    mPrevAttack = 2;
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    params.addVec3(*mViewPos_d, "ViewPos", -1);
    changeChild("槍投げ", &params);
}

}  // namespace uking::ai
