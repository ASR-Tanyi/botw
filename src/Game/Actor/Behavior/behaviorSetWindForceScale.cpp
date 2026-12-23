#include "Game/Actor/Behavior/behaviorSetWindForceScale.h"

namespace uking::behavior {

SetWindForceScale::SetWindForceScale(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

SetWindForceScale::~SetWindForceScale() = default;

bool SetWindForceScale::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SetWindForceScale::enter() {}

void SetWindForceScale::calc() {}

void SetWindForceScale::leave() {}

void SetWindForceScale::loadParams() {
    getStaticParam(&mWindScale_s, "WindScale");
}

}  // namespace uking::behavior
