#include "Game/Actor/actMessageReceiver.h"
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::act {

bool attachToLinkedActorAsParent(MessageReceiver* receiver, ksys::act::Actor* actor) {
    auto& sender = receiver->getSender();
    if (!sender.hasProc())
        return false;

    if (actor->getConnectedCalcParent())
        actor->resetConnectedCalcParent(false);

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&sender, &accessor);
    accessor.setThisActorAsParent(actor, false);
    return true;
}

bool MessageReceiverBlowOffSpin::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x8000021, &mPayload);
}

bool MessageReceiverNestSwarmMaybe::receive(const ksys::Message& message) {
    if (message.getType() != ksys::MessageType(0x8000010))
        return false;

    auto* data = static_cast<MessagePayload<MessageNestSwarmData>*>(message.getUserData());
    if (!data)
        return false;

    data->get(&mPayload.getData());
    auto* actor =
        sead::DynamicCast<ksys::act::Actor>(data->getData().sender.getProc(nullptr, nullptr));
    mSender.acquire(actor, false);
    setReceived(message);
    return true;
}

bool MessageReceiverPreyDead::receive(const ksys::Message& message) {
    if (message.getType() != ksys::MessageType(0x80000a4))
        return false;

    auto* data = static_cast<MessagePayload<MessagePreyDeadData>*>(message.getUserData());
    if (!data)
        return false;

    data->get(&mPayload.getData());
    mSender = mPayload.getData().prey;
    setReceived(message);
    return true;
}

bool MessageReceiverEnemyNotice::receive(const ksys::Message& message) {
    if (message.getType() != ksys::MessageType(0x8000006))
        return false;

    auto* data = static_cast<MessagePayload<MessageEnemyNoticeData>*>(message.getUserData());
    if (!data)
        return false;

    data->get(&mPayload.getData());
    auto* actor =
        sead::DynamicCast<ksys::act::Actor>(data->getData().sender.getProc(nullptr, nullptr));
    mSender.acquire(actor, false);
    setReceived(message);
    return true;
}

bool MessageReceiverTargetNotice::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x8000007, &mPayload);
}

bool MessageReceiverCallCancelMaybe::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x8000008, &mPayload);
}

bool MessageReceiverMagneFollowRatio::receive(const ksys::Message& message) {
    if (message.getType() != ksys::MessageType(0x80000b1))
        return false;

    auto* ratio = static_cast<const f32*>(message.getUserData());
    if (!ratio)
        return false;

    mRatio = *ratio;
    setReceived(message);
    return true;
}

bool MessageReceiverRepairWeapon::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x8000022);
}

bool MessageReceiverGrab::receive(const ksys::Message& message) {
    if (AttentionBinder::receive(message))
        return true;

    if (message.getType() != ksys::MessageType(0x8000001))
        return false;

    auto* proc = static_cast<ksys::act::BaseProc*>(message.getUserData());
    mSender.acquire(proc, false);
    setReceived(message);
    return true;
}

bool MessageReceiverOpenDoor::receive(const ksys::Message& message) {
    if (AttentionBinder::receive(message))
        return true;

    if (message.getType() != ksys::MessageType(0x8000009))
        return false;

    mSender = *static_cast<ksys::act::BaseProcLink*>(message.getUserData());
    setReceived(message);
    return true;
}

bool MessageReceiverDemoCall::receive(const ksys::Message& message) {
    if (message.getType() != ksys::MessageType(0x8000044))
        return false;

    auto* data = static_cast<MessagePayload<ksys::act::BaseProcLink>*>(message.getUserData());
    if (!data)
        return false;

    auto* actor = sead::DynamicCast<ksys::act::Actor>(data->getData().getProc(nullptr, nullptr));
    mSender.acquire(actor, false);
    setReceived(message);
    return true;
}

bool MessageReceiverDetonateBomb::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x800000a);
}

bool MessageReceiver8000047::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x8000047, &mPayload);
}

bool MessageReceiverCancelBomb::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x8000004);
}

bool MessageReceiverAttackerNotice::receive(const ksys::Message& message) {
    if (message.getType() != ksys::MessageType(0x8000017))
        return false;

    auto* data = static_cast<MessagePayload<MessageAttackerNoticeData>*>(message.getUserData());
    if (!data)
        return false;

    data->get(&mPayload.getData());
    auto* actor = sead::DynamicCast<ksys::act::Actor>(data->getData()._0.getProc(nullptr, nullptr));
    mSender.acquire(actor, false);
    setReceived(message);
    return true;
}

bool MessageReceiverTrapActivateOrder::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x8000029, &mPayload);
}

bool MessageReceiverBroadCast::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x8000040, &mPayload);
}

bool MessageReceiverAttackJustGuarded::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x800003e);
}

bool MessageReceiverAttackGuarded::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x800003f);
}

bool MessageReceiverBombRegisterMaybe::receive(const ksys::Message& message) {
    if (message.getType() != ksys::MessageType(0x800003c))
        return false;

    auto* data = static_cast<void**>(message.getUserData());
    if (!data)
        return false;

    mPayload = *data;
    setReceived(message);
    return true;
}

bool MessageReceiverRepairParts::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x800001f, &mPayload);
}

bool MessageReceiverBallOperateMaybe::receive(const ksys::Message& message) {
    if (message.getType() != ksys::MessageType(0x8000037))
        return false;

    auto* data = static_cast<MessagePayload<MessageBallOperateDataMaybe>*>(message.getUserData());
    if (!data)
        return false;

    data->get(&mPayload.getData());
    auto* actor = sead::DynamicCast<ksys::act::Actor>(data->getData()._0.getProc(nullptr, nullptr));
    mSender.acquire(actor, false);
    setReceived(message);
    return true;
}

bool MessageReceiverCreateAtMtx::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x800005d, &mPayload);
}

}  // namespace uking::act
