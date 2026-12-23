#include "Game/Actor/Behavior/behaviorOctarockHideHPGage.h"

namespace uking::behavior {

OctarockHideHPGage::OctarockHideHPGage(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

OctarockHideHPGage::~OctarockHideHPGage() = default;

bool OctarockHideHPGage::init_(sead::Heap* heap) {
    return true;
}

void OctarockHideHPGage::enter() {}

// FIXME: implement
void OctarockHideHPGage::calc() {}

// FIXME: implement
void OctarockHideHPGage::leave() {}

void OctarockHideHPGage::loadParams() {
    getAITreeVariable(&mOctarockFormChangeUnit_a, "OctarockFormChangeUnit");
}

}  // namespace uking::behavior
