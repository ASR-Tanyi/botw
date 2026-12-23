#include "Game/Actor/Behavior/behaviorCreateEasel.h"

namespace uking::behavior {

CreateEasel::CreateEasel(const InitArg& arg) : CreateEaselFromMapUnit(arg) {}

CreateEasel::~CreateEasel() = default;

bool CreateEasel::init_(sead::Heap* heap) {
    return CreateEaselFromMapUnit::init_(heap);
}

void CreateEasel::enter() {
    CreateEaselFromMapUnit::enter();
}

void CreateEasel::calc() {
    CreateEaselFromMapUnit::calc();
}

void CreateEasel::leave() {
    CreateEaselFromMapUnit::leave();
}

void CreateEasel::loadParams() {
    CreateEaselFromMapUnit::loadParams();
}

// FIXME: implement
bool CreateEasel::shouldWakeCreatedActor() const {
    return true;
}

}  // namespace uking::behavior
