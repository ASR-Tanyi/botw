#include "Game/Actor/Behavior/behaviorLynelGearAttackCollision.h"

namespace uking::behavior {

LynelGearAttackCollision::LynelGearAttackCollision(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

LynelGearAttackCollision::~LynelGearAttackCollision() = default;

bool LynelGearAttackCollision::init_(sead::Heap* heap) {
    return true;
}

void LynelGearAttackCollision::enter() {
    _80 = 0.0f;
    _84 = 20.0f;
    _88 = -1.0f;
    _8c = 0;
    _90 = false;
}

// FIXME: implement
void LynelGearAttackCollision::calc() {}

// FIXME: implement
void LynelGearAttackCollision::activateAttackSensorForIndex(s32 idx) {}

void LynelGearAttackCollision::leave() {}

void LynelGearAttackCollision::loadParams() {
    getStaticParam(&mAttackIntensity_s, "AttackIntensity");
    getStaticParam(&mDamageScaleGear0_s, "DamageScaleGear0");
    getStaticParam(&mDamageScaleGear1_s, "DamageScaleGear1");
    getStaticParam(&mDamageScaleGear2_s, "DamageScaleGear2");
    getStaticParam(&mDamageScaleGear3_s, "DamageScaleGear3");
    getStaticParam(&mDamageScaleGearTop_s, "DamageScaleGearTop");
    getStaticParam(&mIsGuardPierce_s, "IsGuardPierce");
    getStaticParam(&mIsForceGuardBreak_s, "IsForceGuardBreak");
    getStaticParam(&mIsIniviciblePierce_s, "IsIniviciblePierce");
    getStaticParam(&mAttackRigidName_s, "AttackRigidName");
}

}  // namespace uking::behavior
