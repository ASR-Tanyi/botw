#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Utils/Thread/MessageAck.h"
#include "KingSystem/Utils/Thread/MessageTransceiverBase.h"
#include "KingSystem/Utils/Thread/MessageTransceiverId.h"

namespace uking::act {

bool MessageSender::sendMessage(const ksys::MesTransceiverId& dest, bool ack) {
    mIsSuccess = false;
    if (!mTransceiver)
        return false;
    return mTransceiver->sendMessage(dest, mType, getUserData(), ack);
}

bool MessageSender::sendMessageToActor(ksys::act::Actor* actor, bool ack) {
    return sendMessage(*actor->getMesTransceiverId(), ack);
}

bool MessageSender::sendMessageToProcLink(ksys::act::BaseProcLink* link, bool ack) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    return sendMessageToAccessor(accessor, ack);
}

bool MessageSender::sendMessageToAccessor(const ksys::act::ActorLinkConstDataAccess& accessor,
                                          bool ack) {
    return sendMessage(*accessor.getMessageTransceiverId(), ack);
}

bool MessageSender::sendMessageOnProcessingThread(const ksys::MesTransceiverId& dest, bool ack) {
    mIsSuccess = false;
    if (!mTransceiver)
        return false;
    return mTransceiver->sendMessageOnProcessingThread(dest, mType, getUserData(), ack);
}

bool MessageSender::sendMessageToActorOnProcessingThread(ksys::act::Actor* actor, bool ack) {
    return sendMessageOnProcessingThread(*actor->getMesTransceiverId(), ack);
}

bool MessageSender::sendMessageToProcLinkOnProcessingThread(ksys::act::BaseProcLink* link,
                                                            bool ack) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    return sendMessageToAccessorOnProcessingThread(accessor, ack);
}

bool MessageSender::sendMessageToAccessorOnProcessingThread(
    const ksys::act::ActorLinkConstDataAccess& accessor, bool ack) {
    return sendMessageOnProcessingThread(*accessor.getMessageTransceiverId(), ack);
}

bool MessageSender::handleAck(const ksys::MessageAck& ack) {
    if (ack.getType() != mType || ack.getUserData() != getUserData())
        return false;

    mIsSuccess = ack.isDestinationValid() && ack.isSuccess();
    return true;
}

MessageSenderCatchWeapon::MessageSenderCatchWeapon(ksys::act::Actor* actor)
    : MessageSender(actor, ksys::MessageType(0x800001e)) {}

MessageCatchWeaponPayload::MessageCatchWeaponPayload() = default;

void MessageCatchWeaponPayload::get(MessageCatchWeaponPayload* other) {
    mLock.lock();
    other->mLink = mLink;
    mLock.unlock();
}

void MessageCatchWeaponPayload::set(ksys::act::BaseProc* proc) {
    mLock.lock();
    mLink.acquire(proc, false);
    mLock.unlock();
}

void MessagePriestBossIronBallStatePayload::get(MessagePriestBossIronBallStatePayload* other) {
    mLock.lock();
    other->_4 = _4;
    other->_8 = _8;
    mLock.unlock();
}

MessageSenderPullOut::MessageSenderPullOut(ksys::act::Actor* actor)
    : MessageSender(actor, ksys::MessageType(0x800001b)) {}

MessagePullOutPayload::MessagePullOutPayload() = default;

void MessagePullOutPayload::get(MessagePullOutPayload* other) {
    mLock.lock();
    other->mLink = mLink;
    mLock.unlock();
}

void MessagePullOutPayload::set(ksys::act::BaseProc* proc) {
    mLock.lock();
    mLink.acquire(proc, false);
    mLock.unlock();
}

}  // namespace uking::act
