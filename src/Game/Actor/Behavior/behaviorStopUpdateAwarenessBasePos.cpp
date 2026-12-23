#include "Game/Actor/Behavior/behaviorStopUpdateAwarenessBasePos.h"

namespace uking::behavior {

StopUpdateAwarenessBasePos::StopUpdateAwarenessBasePos(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

StopUpdateAwarenessBasePos::~StopUpdateAwarenessBasePos() = default;

bool StopUpdateAwarenessBasePos::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void StopUpdateAwarenessBasePos::enter() {}

void StopUpdateAwarenessBasePos::calc() {}

// FIXME: implement
void StopUpdateAwarenessBasePos::leave() {}

void StopUpdateAwarenessBasePos::loadParams() {}

}  // namespace uking::behavior
