#include "Game/Actor/actBeamHelper.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::act {

BeamHelper::BeamHelper(ksys::act::Actor* actor)
    : mActor(actor), mStartSender(actor), mStopSender(actor) {}

void BeamHelper::update() {}

void BeamHelper::sendStartMessage(bool on_processing_thread) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&getActorLink(), &accessor);
    if (!accessor.isStateCalc()) {
        accessor.setProperties(mActor->getMtx(), nullptr, nullptr, nullptr, false, 0, -1);
    }
    if (on_processing_thread)
        mStartSender.sendMessageOnProcessingThread(*accessor.getMessageTransceiverId(), true);
    else
        mStartSender.sendMessage(*accessor.getMessageTransceiverId(), true);
}

void BeamHelper::sendStopMessage(bool on_processing_thread) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&getActorLink(), &accessor);
    if (on_processing_thread)
        mStopSender.sendMessageOnProcessingThread(*accessor.getMessageTransceiverId(), true);
    else
        mStopSender.sendMessage(*accessor.getMessageTransceiverId(), true);
}

}  // namespace uking::act
