#include "Game/Actor/Behavior/behaviorSetMotionType.h"

namespace uking::behavior {

SetMotionType::SetMotionType(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

SetMotionType::~SetMotionType() = default;

bool SetMotionType::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SetMotionType::enter() {}

void SetMotionType::calc() {}

void SetMotionType::leave() {}

void SetMotionType::loadParams() {}

}  // namespace uking::behavior
