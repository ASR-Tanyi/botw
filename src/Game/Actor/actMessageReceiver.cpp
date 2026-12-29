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

// NON_MATCHING: see MessagePayload::get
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

// NON_MATCHING: see MessagePayload::get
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

// NON_MATCHING: see MessagePayload::get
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

// NON_MATCHING: see MessagePayload::get
bool MessageReceiverTargetNotice::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x8000007, &mPayload);
}

// NON_MATCHING: see MessagePayload::get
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

// NON_MATCHING: see MessagePayload::get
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

// NON_MATCHING: see MessagePayload::get
bool MessageReceiverTrapActivateOrder::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x8000029, &mPayload);
}

// NON_MATCHING: see MessagePayload::get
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

// NON_MATCHING: see MessagePayload::get
bool MessageReceiverRepairParts::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x800001f, &mPayload);
}

// NON_MATCHING: see MessagePayload::get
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

MessageReceiverCatchWeapon::MessageReceiverCatchWeapon() = default;

bool MessageReceiverCatchWeapon::receive(const ksys::Message& message) {
    if (message.getType() != ksys::MessageType(0x800001e))
        return false;

    auto* data = static_cast<MessageCatchWeaponPayload*>(message.getUserData());
    if (!data)
        return false;

    data->get(&mPayload);
    setReceived(message);
    return true;
}

bool MessageReceiverFollowRingCtrlMaybe::receive(const ksys::Message& message) {
    if (message.getType() != ksys::MessageType(0x80000df))
        return false;

    const auto* data = static_cast<const MessageFollowRingCtrlDataMaybe*>(message.getUserData());
    if (!data)
        return false;

    mPayload = *data;
    return true;
}

// NON_MATCHING: see MessagePayload::get
bool MessageReceiverFortressDance::receive(const ksys::Message& message) {
    if (message.getType() != ksys::MessageType(0x80000a5))
        return false;

    auto* data = static_cast<MessagePayload<MessageFortressDanceData>*>(message.getUserData());
    if (!data)
        return false;

    data->get(&mPayload.getData());
    auto* actor =
        sead::DynamicCast<ksys::act::Actor>(data->getData().sender.getProc(nullptr, nullptr));
    mSender.acquire(actor, false);
    setReceived(message);
    return true;
}

bool MessageReceiverDamageField::receive(const ksys::Message& message) {
    if (message.getType() != ksys::MessageType(0x8000084))
        return false;

    const auto* data = static_cast<const s32*>(message.getUserData());
    if (!data)
        return false;

    mFieldType = *data;
    setReceived(message);
    return true;
}

bool MessageReceiverPriestBossBananaMode::receive(const ksys::Message& message) {
    if (message.getType() != ksys::MessageType(0x80000d8))
        return false;

    auto* data =
        static_cast<MessagePayload<MessagePriestBossBananaModeData>*>(message.getUserData());
    data->get(&mPayload.getData());
    setReceived(message);
    return true;
}

bool MessageReceiverPriestBossSearchSlotState::receive(const ksys::Message& message) {
    if (message.getType() != ksys::MessageType(0x80000d3))
        return false;

    auto* data = static_cast<MessagePayload<MessagePriestBossStateData>*>(message.getUserData());
    if (!data)
        return false;

    data->get(&mPayload.getData());
    mSender = data->getData().sender;
    setReceived(message);
    return true;
}

// NON_MATCHING: see MessagePayload::get
bool MessageReceiverPriestBossIronBallCtrl::receive(const ksys::Message& message) {
    if (message.getType() != ksys::MessageType(0x80000da))
        return false;

    auto* data = static_cast<MessagePriestBossIronBallCtrlPayload*>(message.getUserData());
    if (!data)
        return false;

    data->get(&mPayload);
    mSender = data->getSender();
    setReceived(message);
    return true;
}

bool MessageReceiverPriestBossModeChanged::receive(const ksys::Message& message) {
    if (message.getType() != ksys::MessageType(0x80000db))
        return false;

    auto* data = static_cast<MessagePayload<MessagePriestBossStateData>*>(message.getUserData());
    if (!data)
        return false;

    data->get(&mPayload.getData());
    mSender = data->getData().sender;
    setReceived(message);
    return true;
}

// NON_MATCHING: see MessagePayload::get
bool MessageReceiverPriestBossPhaseEndState::receive(const ksys::Message& message) {
    if (message.getType() != ksys::MessageType(0x80000dc))
        return false;

    auto* data =
        static_cast<MessagePayload<MessagePriestBossPhaseEndStateData>*>(message.getUserData());
    if (!data)
        return false;

    data->get(&mPayload.getData());
    mSender = data->getData().sender;
    setReceived(message);
    return true;
}

// NON_MATCHING: see MessagePayload::get
bool MessageReceiverPriestBossCloneCtrl::receive(const ksys::Message& message) {
    if (message.getType() != ksys::MessageType(0x80000d5))
        return false;

    auto* data =
        static_cast<MessagePayload<MessagePriestBossCloneCtrlData>*>(message.getUserData());
    if (!data)
        return false;

    data->get(&mPayload.getData());
    mSender = data->getData().sender;
    setReceived(message);
    return true;
}

// NON_MATCHING: see MessagePayload::get
bool MessageReceiverPriestBossCloneBulletThrow::receive(const ksys::Message& message) {
    if (message.getType() != ksys::MessageType(0x80000d4))
        return false;

    auto* data = static_cast<MessagePriestBossCloneBulletThrowPayload*>(message.getUserData());
    if (!data)
        return false;

    data->get(&mPayload);
    mSender = data->getData().sender;
    setReceived(message);
    return true;
}

bool MessageReceiverBossBattleRoomRotate::receive(const ksys::Message& message) {
    if (message.getType() != ksys::MessageType(0x80000d7))
        return false;

    auto* data =
        static_cast<MessagePayload<MessageBossBattleRoomRotateData>*>(message.getUserData());
    data->get(&mPayload.getData());
    setReceived(message);
    return true;
}

bool MessageReceiverPriestBossIronBallStateMaybe::receive(const ksys::Message& message) {
    if (message.getType() != ksys::MessageType(0x80000de))
        return false;

    auto* data = static_cast<MessagePriestBossIronBallStatePayload*>(message.getUserData());
    data->get(&mPayload);
    setReceived(message);
    return true;
}

MessageReceiverPullOut::MessageReceiverPullOut() = default;

bool MessageReceiverPullOut::receive(const ksys::Message& message) {
    if (message.getType() != ksys::MessageType(0x800001b))
        return false;

    auto* data = static_cast<MessagePullOutPayload*>(message.getUserData());
    if (!data)
        return false;

    data->get(&mPayload);
    auto* actor = sead::DynamicCast<ksys::act::Actor>(data->getLink().getProc(nullptr, nullptr));
    mSender.acquire(actor, false);
    setReceived(message);
    return true;
}

// NON_MATCHING: see MessagePayload::get
bool MessageReceiverLaunchUp::receive(const ksys::Message& message) {
    if (message.getType() != ksys::MessageType(0x80000a9))
        return false;

    auto* data = static_cast<MessagePayload<MessageLaunchUpData>*>(message.getUserData());
    if (!data)
        return false;

    data->get(&mPayload.getData());
    auto* actor =
        sead::DynamicCast<ksys::act::Actor>(data->getData().sender.getProc(nullptr, nullptr));
    mSender.acquire(actor, false);
    setReceived(message);
    return true;
}

bool MessageReceiverWolfLinkWarp::receive(const ksys::Message& message) {
    if (message.getType() != ksys::MessageType(0x80000a8))
        return false;

    auto* data = static_cast<const s32*>(message.getUserData());
    mWarpType = *data;
    setReceived(message);
    return true;
}

}  // namespace uking::act
