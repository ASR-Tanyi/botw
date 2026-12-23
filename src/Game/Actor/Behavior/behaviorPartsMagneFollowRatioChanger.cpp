#include "Game/Actor/Behavior/behaviorPartsMagneFollowRatioChanger.h"

namespace uking::behavior {

PartsMagneFollowRatioChanger::PartsMagneFollowRatioChanger(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

PartsMagneFollowRatioChanger::~PartsMagneFollowRatioChanger() = default;

bool PartsMagneFollowRatioChanger::init_(sead::Heap* heap) {
    return true;
}

void PartsMagneFollowRatioChanger::enter() {}

// FIXME: implement
void PartsMagneFollowRatioChanger::calc() {}

// FIXME: implement
void PartsMagneFollowRatioChanger::leave() {}

void PartsMagneFollowRatioChanger::loadParams() {
    getStaticParam(&mRatio_s, "Ratio");
    getStaticParam(&mPartsName_s, "PartsName");
}

}  // namespace uking::behavior
