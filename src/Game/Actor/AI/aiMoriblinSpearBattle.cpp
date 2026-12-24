#include "Game/Actor/AI/aiMoriblinSpearBattle.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

MoriblinSpearBattle::MoriblinSpearBattle(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

void MoriblinSpearBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void MoriblinSpearBattle::changeToCloseRange() {
    addDamageCallback(mActor, 4, &_90);
    const sead::Vector3f pos = *mTargetPos_d;
    ksys::act::ai::InlineParamPack params;
    params.addVec3(pos, "TargetPos", -1);
    changeChild("近距離", &params);
}

void MoriblinSpearBattle::changeToForcedSmallAttackChild() {
    addDamageCallback(mActor, 4, &_90);
    const sead::Vector3f pos = *mTargetPos_d;
    ksys::act::ai::InlineParamPack params;
    params.addVec3(pos, "TargetPos", -1);
    changeChild("強制小攻撃", &params);
}

void MoriblinSpearBattle::changeToMidRangeChild() {
    addDamageCallback(mActor, 4, &_90);
    const sead::Vector3f pos = *mTargetPos_d;
    ksys::act::ai::InlineParamPack params;
    params.addVec3(pos, "TargetPos", -1);
    changeChild("中距離", &params);
}

void MoriblinSpearBattle::leave_() {
    removeDamageCallback(mActor, &_90);
}

void MoriblinSpearBattle::loadParams_() {
    getStaticParam(&mFarDist_s, "FarDist");
    getStaticParam(&mOutDist_s, "OutDist");
    getStaticParam(&mNearDist_s, "NearDist");
    getStaticParam(&mBaseDist_s, "BaseDist");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mAttackIntervalIntensity_s, "AttackIntervalIntensity");
    getStaticParam(&mAttackStartRotate_s, "AttackStartRotate");
    getStaticParam(&mForceAttackDist_s, "ForceAttackDist");
}

bool MoriblinSpearBattle::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

}  // namespace uking::ai
