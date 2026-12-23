#include "Game/Actor/Behavior/behaviorGiantGuardWeakPoint.h"

namespace uking::behavior {

GiantGuardWeakPoint::GiantGuardWeakPoint(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

GiantGuardWeakPoint::~GiantGuardWeakPoint() = default;

// FIXME: implement
bool GiantGuardWeakPoint::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void GiantGuardWeakPoint::enter() {}

// FIXME: implement
void GiantGuardWeakPoint::calc() {}

// FIXME: implement
bool GiantGuardWeakPoint::isPlayerCameraAimingAtActor() {
    return false;
}

void GiantGuardWeakPoint::leave() {
    mPart.leave();
}

void GiantGuardWeakPoint::loadParams() {
    getStaticParam(&mTargetBone_s, "TargetBone");
    getStaticParam(&mDelayTime_s, "DelayTime");
    getStaticParam(&mWeakPointArmorIdx_s, "WeakPointArmorIdx");
    getStaticParam(&mGuardAngleRange_s, "GuardAngleRange");
    getStaticParam(&mRestLifeRate_s, "RestLifeRate");
    getStaticParam(&mGuardStartAS_s, "GuardStartAS");
    getStaticParam(&mGuardLoopAS_s, "GuardLoopAS");
    getStaticParam(&mGuardEndAS_s, "GuardEndAS");
    getStaticParam(&mGuardTgName_s, "GuardTgName");
    getStaticParam(&mPartialBoneName_s, "PartialBoneName");
    getAITreeVariable(&mGiantPartBoneUnit_a, "GiantPartBoneUnit");
}

}  // namespace uking::behavior
