#include "Game/Actor/AI/aiLynelArrowBattle.h"
#include "Game/Actor/Action/actionWeaponRequest.h"

namespace uking::ai {

LynelArrowBattle::LynelArrowBattle(const InitArg& arg) : EnemyBattle(arg) {}

LynelArrowBattle::~LynelArrowBattle() = default;

bool LynelArrowBattle::init_(sead::Heap* heap) {
    return EnemyBattle::init_(heap);
}

void LynelArrowBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    mRemainingAttackCount = *mAttackCount_s;
    EnemyBattle::enter_(params);
}

void LynelArrowBattle::calc_() {
    EnemyBattle::calc_();
}

void LynelArrowBattle::leave_() {
    action::requestWeaponAction(mActor, *mWeaponIdx_s, 5);
    EnemyBattle::leave_();
}

void LynelArrowBattle::changeToBattlePrepare() {
    EnemyBattle::changeToBattlePrepare();
}

bool LynelArrowBattle::isReadyToAttack() {
    return true;
}

void LynelArrowBattle::changeToBattleAttack() {
    --mRemainingAttackCount;
    EnemyBattle::changeToBattleAttack();
}

bool LynelArrowBattle::isFinished() const {
    return mFlags.isOn(Flag::Finished) ||
           (getCurrentChild()->isFinished() && *mAttackCount_s > 0 && mRemainingAttackCount < 1);
}

void LynelArrowBattle::loadParams_() {
    EnemyBattle::loadParams_();
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mAttackCount_s, "AttackCount");
    getStaticParam(&mFrontCheckBoneName_s, "FrontCheckBoneName");
    getStaticParam(&mFrontDirFromBone_s, "FrontDirFromBone");
}

}  // namespace uking::ai
