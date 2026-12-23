#include "Game/Actor/Area/Action/actionAreaOutRecreateActorAction.h"

namespace uking::action {

AreaOutRecreateActorAction::AreaOutRecreateActorAction(const InitArg& arg) : AreaActionBase(arg) {}

AreaOutRecreateActorAction::~AreaOutRecreateActorAction() {
    mContactLayers.freeBuffer();
}

bool AreaOutRecreateActorAction::init_(sead::Heap* heap) {
    mContactLayers.tryAllocBuffer(2, heap);
    if (!mContactLayers.isBufferReady())
        return false;

    mContactLayers[0].layer = ksys::phys::ContactLayer::SensorObject;
    mContactLayers[1].layer = ksys::phys::ContactLayer::SensorSmallObject;
    return true;
}

void AreaOutRecreateActorAction::preObserve() {
    _58 = 0;
}

}  // namespace uking::action
