#include "Game/Actor/Action/actionAttackASController.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/Action/actionWeaponRequest.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

AttackASController::AttackASController(ksys::act::ai::ActionBase* action) : ASController(action) {}

void AttackASController::enter(ksys::act::ai::InlineParamPack* params) {
    mHasAttacked = false;
    if (*mIsIgnoreSmallHit_s)
        ai::addDamageCallback(mAction->getActor(), 4, &mDamageCallback);
}

void AttackASController::calc() {
    if (ai::hasEnemyPendingDamageHitMaybe(mAction->getActor())) {
        setFailed();
        return;
    }

    const f32 range = act::getWeaponJustAvoidAcceptRange(mAction->getActor(), *mWeaponIdx_s);
    ai::notifyPlayerJustAvoidOnAttackAS(mAction->getActor(), range + *mJustAvoidSideDist_s,
                                        range + *mJustAvoidBackDist_s, *mJustAvoidAngle_s,
                                        getASSlot());

    ksys::as::ASEventInfo info;
    if (checkAttackStartASEvent(&info)) {
        startAttackAS(*mWeaponIdx_s, 1.0f, info.value, mHasAttacked);
        mHasAttacked = true;
    } else if (checkAttackEndASEvent()) {
        requestWeaponAttackEnd(mAction->getActor(), *mWeaponIdx_s);
    }
}

void AttackASController::leave() {
    requestWeaponAttackEnd(mAction->getActor(), *mWeaponIdx_s);
    ai::removeDamageCallback(mAction->getActor(), &mDamageCallback);
}

void AttackASController::loadParams() {
    getStaticParam(&mJustAvoidAngle_s, "JustAvoidAngle");
    getStaticParam(&mJustAvoidBackDist_s, "JustAvoidBackDist");
    getStaticParam(&mJustAvoidSideDist_s, "JustAvoidSideDist");
    getStaticParam(&mIsNoRodAttack_s, "IsNoRodAttack");
    getStaticParam(&mIsNoColRodAttack_s, "IsNoColRodAttack");
    getStaticParam(&mIsIgnoreSmallHit_s, "IsIgnoreSmallHit");
    getStaticParam(&mRodAttackDelayTime_s, "RodAttackDelayTime");
    loadWeaponIdxParam();
}

void AttackASController::loadWeaponIdxParam() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
}

void AttackASController::startAttackAS(s32 weapon_idx, f32 a2, const sead::SafeString& dir,
                                       bool a4) {
    sead::BitFlag8 flags = 0;
    if (a4) {
        startAttack(mAction->getActor(), weapon_idx, mAttackFlags | 0x40, a2, dir, 1.0f, &flags, 1);
    } else {
        startAttack(mAction->getActor(), weapon_idx, mAttackFlags, a2, dir, 1.0f, &flags, 1);
    }
}

void AttackASController::startAttack(ksys::act::Actor* actor, s32 weapon_idx, s32 attack_flags,
                                     f32 a4, const sead::SafeString& dir, f32 a6,
                                     const sead::BitFlag8* a7, s32 a8) {
    sead::BitFlag8 flags = *a7;
    if (_89)
        flags.set(0x20);

    if (*mIsNoRodAttack_s) {
        ai::startWeaponAttackWithDirMaybe(actor, weapon_idx, attack_flags, a4, &dir, a6, &flags,
                                          a8);
    } else if (*mIsNoColRodAttack_s) {
        ai::attackWithDirTypeStringNoCol(actor, weapon_idx, attack_flags, a4, &dir, a6, &flags, a8,
                                         1, *mRodAttackDelayTime_s, 1);
    } else {
        ai::attackWithDirTypeString(actor, weapon_idx, attack_flags, a4, &dir, a6, &flags, a8, 1,
                                    *mRodAttackDelayTime_s, 1);
    }
}

bool AttackASController::checkAttackStartASEvent(ksys::as::ASEventInfo* info) {
    return ai::checkASAttackEventStart(mAction->getActor(), info, 0, 0);
}

bool AttackASController::checkAttackEndASEvent() {
    return ai::checkASAttackEventEnd(mAction->getActor(), nullptr, 0, 0);
}

}  // namespace uking::action
