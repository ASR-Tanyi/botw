#include "Game/Actor/Behavior/behaviorHideLifeGage.h"

namespace uking::behavior {

HideLifeGage::HideLifeGage(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

HideLifeGage::~HideLifeGage() = default;

bool HideLifeGage::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void HideLifeGage::enter() {}

void HideLifeGage::calc() {}

// FIXME: implement
void HideLifeGage::leave() {}

void HideLifeGage::loadParams() {}

}  // namespace uking::behavior
