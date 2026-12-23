#include "Game/Actor/actMessageReceiver.h"
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::act {

bool MessageReceiverBlowOffSpin::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x8000021, &mPayload);
}

MessageReceiverBlowOffSpin::~MessageReceiverBlowOffSpin() = default;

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

MessageReceiverNestSwarmMaybe::~MessageReceiverNestSwarmMaybe() = default;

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

MessageReceiverPreyDead::~MessageReceiverPreyDead() = default;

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

MessageReceiverEnemyNotice::~MessageReceiverEnemyNotice() = default;

bool MessageReceiverTargetNotice::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x8000007, &mPayload);
}

MessageReceiverTargetNotice::~MessageReceiverTargetNotice() = default;

bool MessageReceiverCallCancelMaybe::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x8000008, &mPayload);
}

MessageReceiverCallCancelMaybe::~MessageReceiverCallCancelMaybe() = default;

bool MessageReceiverRepairWeapon::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x8000022);
}

MessageReceiverRepairWeapon::~MessageReceiverRepairWeapon() = default;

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

MessageReceiverDemoCall::~MessageReceiverDemoCall() = default;

bool MessageReceiverDetonateBomb::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x800000a);
}

MessageReceiverDetonateBomb::~MessageReceiverDetonateBomb() = default;

bool MessageReceiver8000047::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x8000047, &mPayload);
}

MessageReceiver8000047::~MessageReceiver8000047() = default;

bool MessageReceiverCancelBomb::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x8000004);
}

MessageReceiverCancelBomb::~MessageReceiverCancelBomb() = default;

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

MessageReceiverAttackerNotice::~MessageReceiverAttackerNotice() = default;

bool MessageReceiverTrapActivateOrder::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x8000029, &mPayload);
}

MessageReceiverTrapActivateOrder::~MessageReceiverTrapActivateOrder() = default;

bool MessageReceiverBroadCast::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x8000040, &mPayload);
}

MessageReceiverBroadCast::~MessageReceiverBroadCast() = default;

bool MessageReceiverAttackJustGuarded::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x800003e);
}

MessageReceiverAttackJustGuarded::~MessageReceiverAttackJustGuarded() = default;

bool MessageReceiverAttackGuarded::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x800003f);
}

MessageReceiverAttackGuarded::~MessageReceiverAttackGuarded() = default;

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

MessageReceiverBombRegisterMaybe::~MessageReceiverBombRegisterMaybe() = default;

bool MessageReceiverRepairParts::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x800001f, &mPayload);
}

MessageReceiverRepairParts::~MessageReceiverRepairParts() = default;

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

MessageReceiverBallOperateMaybe::~MessageReceiverBallOperateMaybe() = default;

}  // namespace uking::act
