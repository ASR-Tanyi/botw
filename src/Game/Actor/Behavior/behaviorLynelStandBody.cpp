#include "Game/Actor/Behavior/behaviorLynelStandBody.h"

namespace uking::behavior {

LynelStandBody::LynelStandBody(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

LynelStandBody::~LynelStandBody() = default;

bool LynelStandBody::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void LynelStandBody::enter() {}

void LynelStandBody::calc() {}

// FIXME: implement
void LynelStandBody::leave() {}

void LynelStandBody::loadParams() {
    getStaticParam(&mStandRatioFB_s, "StandRatioFB");
    getStaticParam(&mStandRatioLR_s, "StandRatioLR");
    getAITreeVariable(&mLynelBodyControlUnit_a, "LynelBodyControlUnit");
}

}  // namespace uking::behavior
