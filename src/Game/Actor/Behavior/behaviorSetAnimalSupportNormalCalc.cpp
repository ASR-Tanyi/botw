#include "Game/Actor/Behavior/behaviorSetAnimalSupportNormalCalc.h"

namespace uking::behavior {

SetAnimalSupportNormalCalc::SetAnimalSupportNormalCalc(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

SetAnimalSupportNormalCalc::~SetAnimalSupportNormalCalc() = default;

bool SetAnimalSupportNormalCalc::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SetAnimalSupportNormalCalc::enter() {}

void SetAnimalSupportNormalCalc::calc() {}

// FIXME: implement
void SetAnimalSupportNormalCalc::leave() {}

void SetAnimalSupportNormalCalc::loadParams() {
    getStaticParam(&mRayCastLength_s, "RayCastLength");
    getStaticParam(&mPriorRayCastLength_s, "PriorRayCastLength");
    getStaticParam(&mPosteriorLimbOffset_s, "PosteriorLimbOffset");
    getStaticParam(&mPriorLimbOffset_s, "PriorLimbOffset");
}

}  // namespace uking::behavior
