#include "Game/Actor/Behavior/behaviorCutGrass.h"

namespace uking::behavior {

CutGrass::CutGrass(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

CutGrass::~CutGrass() = default;

bool CutGrass::init_(sead::Heap* heap) {
    return true;
}

void CutGrass::enter() {}

// FIXME: implement
void CutGrass::calc() {}

void CutGrass::leave() {}

void CutGrass::loadParams() {
    getStaticParam(&mCutRange_s, "CutRange");
    getStaticParam(&mIntensity_s, "Intensity");
    getStaticParam(&mIsCallEffect_s, "IsCallEffect");
}

}  // namespace uking::behavior
