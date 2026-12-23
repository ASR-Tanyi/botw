#include "Game/Actor/Behavior/behaviorAnimalNeckRotate.h"

namespace uking::behavior {

AnimalNeckRotate::AnimalNeckRotate(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

AnimalNeckRotate::~AnimalNeckRotate() = default;

bool AnimalNeckRotate::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void AnimalNeckRotate::enter() {}

// FIXME: implement
void AnimalNeckRotate::calc() {}

// FIXME: implement
void AnimalNeckRotate::leave() {}

void AnimalNeckRotate::loadParams() {
    getStaticParam(&mLimitAngleLR_s, "LimitAngleLR");
    getStaticParam(&mRotRate_s, "RotRate");
    getStaticParam(&mResetRotRate_s, "ResetRotRate");
    getStaticParam(&mIsUseParentRotOffset_s, "IsUseParentRotOffset");
}

}  // namespace uking::behavior
