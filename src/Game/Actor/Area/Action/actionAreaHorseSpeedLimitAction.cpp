#include "Game/Actor/Area/Action/actionAreaHorseSpeedLimitAction.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

AreaHorseSpeedLimitAction::AreaHorseSpeedLimitAction(const InitArg& arg) : AreaActionBase(arg) {}

AreaHorseSpeedLimitAction::~AreaHorseSpeedLimitAction() {
    mContactLayers.freeBuffer();
}

bool AreaHorseSpeedLimitAction::init_(sead::Heap* heap) {
    mContactLayers.tryAllocBuffer(2, heap);
    if (!mContactLayers.isBufferReady())
        return false;

    mContactLayers[0].layer = ksys::phys::ContactLayer::SensorEnemy;
    mContactLayers[1].layer = ksys::phys::ContactLayer::SensorHorse;
    return true;
}

}  // namespace uking::action
