#include "Game/Actor/Area/Action/actionAreaRecreateActorAction.h"

namespace uking::action {

AreaRecreateActorAction::AreaRecreateActorAction(const InitArg& arg) : AreaActionBase(arg) {}

AreaRecreateActorAction::~AreaRecreateActorAction() {
    mContactLayers.freeBuffer();
}

bool AreaRecreateActorAction::init_(sead::Heap* heap) {
    mContactLayers.tryAllocBuffer(2, heap);
    if (!mContactLayers.isBufferReady())
        return false;

    mContactLayers[0].layer = ksys::phys::ContactLayer::SensorObject;
    mContactLayers[1].layer = ksys::phys::ContactLayer::SensorSmallObject;
    return true;
}

}  // namespace uking::action
