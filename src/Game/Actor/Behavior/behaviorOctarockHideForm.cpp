#include "Game/Actor/Behavior/behaviorOctarockHideForm.h"

namespace uking::behavior {

OctarockHideForm::OctarockHideForm(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

OctarockHideForm::~OctarockHideForm() = default;

bool OctarockHideForm::init_(sead::Heap* heap) {
    return true;
}

void OctarockHideForm::enter() {}

// FIXME: implement
void OctarockHideForm::calc() {}

// FIXME: implement
void OctarockHideForm::leave() {}

void OctarockHideForm::loadParams() {
    getAITreeVariable(&mOctarockFormChangeUnit_a, "OctarockFormChangeUnit");
}

}  // namespace uking::behavior
