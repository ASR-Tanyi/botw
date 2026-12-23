#include "Game/Actor/Behavior/behaviorForceDispLifeGage.h"

namespace uking::behavior {

ForceDispLifeGage::ForceDispLifeGage(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

ForceDispLifeGage::~ForceDispLifeGage() = default;

bool ForceDispLifeGage::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void ForceDispLifeGage::enter() {}

// FIXME: implement
void ForceDispLifeGage::calc() {}

// FIXME: implement
bool ForceDispLifeGage::isTargetPlayerOrDamage() const {
    return false;
}

// FIXME: implement
void ForceDispLifeGage::leave() {}

void ForceDispLifeGage::loadParams() {
    getStaticParam(&mIsOnlyPlayer_s, "IsOnlyPlayer");
}

}  // namespace uking::behavior
