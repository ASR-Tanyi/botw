#include "Game/Actor/Behavior/behaviorForceFallCliffEdgeChanger.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::behavior {

ForceFallCliffEdgeChanger::ForceFallCliffEdgeChanger(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

ForceFallCliffEdgeChanger::~ForceFallCliffEdgeChanger() = default;

bool ForceFallCliffEdgeChanger::init_(sead::Heap* heap) {
    return true;
}

void ForceFallCliffEdgeChanger::enter() {
    if (auto* controller = mActor->getCharacterController()) {
        _30 = controller->getFlags118().isOn(0x4000);
        if (!*mState_s)
            controller->getFlags118().reset(0x4000);
        else
            controller->getFlags118().set(0x4000);
    }
}

void ForceFallCliffEdgeChanger::calc() {}

void ForceFallCliffEdgeChanger::leave() {
    if (auto* controller = mActor->getCharacterController()) {
        if (!_30)
            controller->getFlags118().reset(0x4000);
        else
            controller->getFlags118().set(0x4000);
    }
}

void ForceFallCliffEdgeChanger::loadParams() {
    getStaticParam(&mState_s, "State");
}

}  // namespace uking::behavior
