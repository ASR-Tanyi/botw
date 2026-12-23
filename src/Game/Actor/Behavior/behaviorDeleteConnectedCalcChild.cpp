#include "Game/Actor/Behavior/behaviorDeleteConnectedCalcChild.h"

namespace uking::behavior {

DeleteConnectedCalcChild::DeleteConnectedCalcChild(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

DeleteConnectedCalcChild::~DeleteConnectedCalcChild() = default;

bool DeleteConnectedCalcChild::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void DeleteConnectedCalcChild::enter() {}

void DeleteConnectedCalcChild::calc() {}

void DeleteConnectedCalcChild::leave() {}

void DeleteConnectedCalcChild::loadParams() {}

}  // namespace uking::behavior
