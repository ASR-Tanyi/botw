#include "Game/Actor/Action/actionKnockBackHitImpactForce.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"

namespace uking::action {

KnockBackHitImpactForce::KnockBackHitImpactForce(const InitArg& arg) : ActionEx(arg) {}

bool KnockBackHitImpactForce::isChangeable() const {
    return true;
}

void KnockBackHitImpactForce::enter_(ksys::act::ai::InlineParamPack* params) {
    ActionEx::enter_(params);
}

bool KnockBackHitImpactForce::isImpactFinished() {
    return isFinishedAS(0, 0);
}

void KnockBackHitImpactForce::calcImpactDir(sead::Vector3f* dir, ksys::act::Actor* actor,
                                            act::DamageManagerBase* damage_mgr) {
    ai::getDamageImpactDir(dir, actor, damage_mgr);
}

bool KnockBackHitImpactForce::updateImpactDirOnHitMaybe(sead::Vector3f* dir,
                                                        act::DamageManagerBase* damage_mgr) {
    return damage_mgr && damage_mgr->getDamageDirection(dir);
}

void KnockBackHitImpactForce::loadParams_() {
    getStaticParam(&mHitImpactForceSmallSwordS_s, "HitImpactForceSmallSwordS");
    getStaticParam(&mHitImpactForceSmallSwordL_s, "HitImpactForceSmallSwordL");
    getStaticParam(&mHitImpactForceLargeSwordS_s, "HitImpactForceLargeSwordS");
    getStaticParam(&mHitImpactForceLargeSwordL_s, "HitImpactForceLargeSwordL");
    getStaticParam(&mHitImpactForceSpearS_s, "HitImpactForceSpearS");
    getStaticParam(&mHitImpactForceSpearL_s, "HitImpactForceSpearL");
    getStaticParam(&mVelReduce_s, "VelReduce");
    getStaticParam(&mHighSpeedY_s, "HighSpeedY");
    getStaticParam(&mVelReduceY_s, "VelReduceY");
}

void KnockBackHitImpactForce::calc_() {
    ActionEx::calc_();
}

}  // namespace uking::action
