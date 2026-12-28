#include "Game/Actor/Behavior/behaviorStopUpdateAwarenessBasePos.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

StopUpdateAwarenessBasePos::StopUpdateAwarenessBasePos(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

StopUpdateAwarenessBasePos::~StopUpdateAwarenessBasePos() = default;

bool StopUpdateAwarenessBasePos::init_(sead::Heap* heap) {
    return true;
}

void StopUpdateAwarenessBasePos::enter() {
    if (auto* awareness = mActor->getAwareness())
        awareness->setFlag(ksys::act::AwarenessInstance::Flag::FixedEyePos);
}

void StopUpdateAwarenessBasePos::calc() {}

void StopUpdateAwarenessBasePos::leave() {
    if (auto* awareness = mActor->getAwareness())
        awareness->resetFlag(ksys::act::AwarenessInstance::Flag::FixedEyePos);
}

void StopUpdateAwarenessBasePos::loadParams() {}

}  // namespace uking::behavior
