#include "Game/Actor/Behavior/behaviorNPCTerrorNeckControl.h"

namespace uking::behavior {

NPCTerrorNeckControl::NPCTerrorNeckControl(const InitArg& arg) : NeckControlBase(arg) {}

NPCTerrorNeckControl::~NPCTerrorNeckControl() = default;

// FIXME: implement
bool NPCTerrorNeckControl::init_(sead::Heap* heap) {
    return true;
}

void NPCTerrorNeckControl::enter() {
    NeckControlBase::enter();
}

void NPCTerrorNeckControl::calc() {
    NeckControlBase::calc();
}

void NPCTerrorNeckControl::leave() {
    NeckControlBase::leave();
}

void NPCTerrorNeckControl::loadParams() {
    NeckControlBase::loadParams();
}

// FIXME: implement
void NPCTerrorNeckControl::calcLookAtPos(sead::Vector3f* pos) {}

}  // namespace uking::behavior
