#include "Game/Actor/Area/Action/actionAreaHorseSpeedLimitAction.h"
#include "Game/Actor/actHorseBase.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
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

bool AreaHorseSpeedLimitAction::observeActor(const ksys::act::ActorLinkConstDataAccess& accessor) {
    ksys::act::ActorLinkConstDataAccess horse;
    horse.acquireActor(accessor);
    if (act::HorseBase::isHorse(horse))
        sendMessage(*horse.getMessageTransceiverId(), ksys::MessageType(0x3800014), nullptr);
    return false;
}

}  // namespace uking::action
