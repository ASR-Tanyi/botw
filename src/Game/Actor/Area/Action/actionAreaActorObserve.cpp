#include "Game/Actor/Area/Action/actionAreaActorObserve.h"
#include "Game/Actor/actAreaManagement.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

AreaActorObserve::AreaActorObserve(const InitArg& arg) : AreaActionBase(arg) {}

AreaActorObserve::~AreaActorObserve() {
    mContactLayers.freeBuffer();
}

bool AreaActorObserve::init_(sead::Heap* heap) {
    mContactLayers.tryAllocBuffer(7, heap);
    if (!mContactLayers.isBufferReady())
        return false;

    mContactLayers[0].layer = ksys::phys::ContactLayer::SensorObject;
    mContactLayers[1].layer = ksys::phys::ContactLayer::SensorSmallObject;
    mContactLayers[2].layer = ksys::phys::ContactLayer::SensorEnemy;
    mContactLayers[4].layer = ksys::phys::ContactLayer::SensorHorse;
    mContactLayers[3].layer = ksys::phys::ContactLayer::SensorNPC;
    mContactLayers[5].layer = ksys::phys::ContactLayer::SensorChemical;
    mContactLayers[6].layer = ksys::phys::ContactLayer::SensorAttackPlayer;
    return true;
}

void AreaActorObserve::loadParams_() {
    getMapUnitParam(&mCount_m, "Count");
    getMapUnitParam(&mIsSendMessage_m, "IsSendMessage");
    getMapUnitParam(&mDefaultBasicSignal_m, "DefaultBasicSignal");
    loadMapUnitParams();
}

void AreaActorObserve::preObserve() {
    mObservedCount = 0;
}

bool AreaActorObserve::observeActor(const ksys::act::ActorLinkConstDataAccess& accessor) {
    if (!accessor.hasProc())
        return false;

    if (isObserveTarget(accessor)) {
        ++mObservedCount;
        if (*mIsSendMessage_m)
            sendMessage(*accessor.getMessageTransceiverId(), ksys::MessageType(0x3000009), nullptr);
    }

    if (*mIsSendMessage_m)
        return false;

    return *mCount_m <= mObservedCount;
}

void AreaActorObserve::loadMapUnitParams() {}

bool AreaActorObserve::isObserveTarget(const ksys::act::ActorLinkConstDataAccess& accessor) {
    return false;
}

void AreaActorObserve::postObserve() {
    auto* area = sead::DynamicCast<act::AreaManagement>(mActor);
    if (area && area->is843()) {
        if (*mCount_m <= mObservedCount)
            mActor->emitBasicSigOn();
        else
            mActor->emitBasicSigOff();
    } else {
        if (*mDefaultBasicSignal_m)
            mActor->emitBasicSigOn();
        else
            mActor->emitBasicSigOff();
    }
}

}  // namespace uking::action
