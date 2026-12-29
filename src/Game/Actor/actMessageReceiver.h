#pragma once

#include "Game/Actor/actAttentionBinder.h"
#include "Game/Actor/actMessagePayload.h"
#include "Game/Actor/actMessageReceiverBase.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::act {

class MessageReceiverBlowOffSpin : public MessageReceiver {
public:
    ~MessageReceiverBlowOffSpin() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override { mPayload.reset(); }

    MessagePayload<MessageBlowOffSpinData> mPayload;
};

class MessageReceiverNestSwarmMaybe : public MessageReceiver {
public:
    ~MessageReceiverNestSwarmMaybe() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}

    MessagePayload<MessageNestSwarmData> mPayload;
};

class MessageReceiverPreyDead : public MessageReceiver {
public:
    ~MessageReceiverPreyDead() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}

    MessagePayload<MessagePreyDeadData> mPayload;
};

class MessageReceiverEnemyNotice : public MessageReceiver {
public:
    ~MessageReceiverEnemyNotice() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override { mPayload.getData().reset(); }

    MessagePayload<MessageEnemyNoticeData> mPayload;
};

class MessageReceiverTargetNotice : public MessageReceiver {
public:
    ~MessageReceiverTargetNotice() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}

    MessagePayload<ksys::act::BaseProcLink> mPayload;
};

class MessageReceiverCallCancelMaybe : public MessageReceiver {
public:
    ~MessageReceiverCallCancelMaybe() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}

    MessagePayload<ksys::act::BaseProcLink> mPayload;
};

class MessageReceiverMagneFollowRatio : public MessageReceiver {
public:
    ~MessageReceiverMagneFollowRatio() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}

    f32 mRatio = 1.0f;
};

class MessageReceiverRepairWeapon : public MessageReceiver {
public:
    ~MessageReceiverRepairWeapon() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}
};

class MessageReceiverSetParentActor : public MessageReceiver {
public:
    ~MessageReceiverSetParentActor() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}

    MessagePayload<ksys::act::BaseProcLink> mPayload;
};

class MessageReceiverUnsetParentActor : public MessageReceiver {
public:
    ~MessageReceiverUnsetParentActor() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}
};

class MessageReceiverSetActorFlag13Maybe : public MessageReceiver {
public:
    ~MessageReceiverSetActorFlag13Maybe() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}
};

class MessageReceiverOnBoardMaybe : public MessageReceiver {
public:
    ~MessageReceiverOnBoardMaybe() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}

    MessagePayload<MessageOnBoardDataMaybe> mPayload;
};

class MessageReceiverDamageField : public MessageReceiver {
public:
    ~MessageReceiverDamageField() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}

    s32 mFieldType = 2;
};

class MessageReceiverCreateAtMtx : public MessageReceiver {
public:
    ~MessageReceiverCreateAtMtx() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}

    MessagePayload<MessageCreateAtMtxData> mPayload;
};

class MessageReceiverGerudoHeroShockMaybe : public MessageReceiver {
public:
    bool receive(const ksys::Message& message) override { return receiveImpl(message, 0x800009b); }
    void resetPayload() override {}
};

class MessageReceiverGrab : public AttentionBinder {
public:
    MessageReceiverGrab() : AttentionBinder(0x1800004) {}

    bool receive(const ksys::Message& message) override;
};

class MessageReceiverOpenDoor : public AttentionBinder {
public:
    MessageReceiverOpenDoor() : AttentionBinder(0x1800005) {}

    bool receive(const ksys::Message& message) override;
};

class MessageReceiverDemoCall : public MessageReceiver {
public:
    ~MessageReceiverDemoCall() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}
};

class MessageReceiverDetonateBomb : public MessageReceiver {
public:
    ~MessageReceiverDetonateBomb() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}
};

class MessageReceiver8000047 : public MessageReceiver {
public:
    ~MessageReceiver8000047() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override { mPayload.set({}); }

    MessagePayload<s32> mPayload;
};

class MessageReceiverCancelBomb : public MessageReceiver {
public:
    ~MessageReceiverCancelBomb() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}
};

class MessageReceiverAttackerNotice : public MessageReceiver {
public:
    ~MessageReceiverAttackerNotice() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}

    MessagePayload<MessageAttackerNoticeData> mPayload;
};

class MessageReceiverTrapActivateOrder : public MessageReceiver {
public:
    ~MessageReceiverTrapActivateOrder() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}

    MessagePayload<MessageTrapActivateOrderData> mPayload;
};

class MessageReceiverBroadCast : public MessageReceiver {
public:
    ~MessageReceiverBroadCast() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}

    MessagePayload<ksys::act::BaseProcLink> mPayload;
};

class MessageReceiverAttackJustGuarded : public MessageReceiver {
public:
    ~MessageReceiverAttackJustGuarded() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}
};

class MessageReceiverAttackGuarded : public MessageReceiver {
public:
    ~MessageReceiverAttackGuarded() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}
};

class MessageReceiverBombRegisterMaybe : public MessageReceiver {
public:
    ~MessageReceiverBombRegisterMaybe() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}

    void* mPayload = nullptr;
};

class MessageReceiverRepairParts : public MessageReceiver {
public:
    ~MessageReceiverRepairParts() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}

    MessagePayload<ksys::act::BaseProcLink> mPayload;
};

class MessageReceiverBallOperateMaybe : public MessageReceiver {
public:
    ~MessageReceiverBallOperateMaybe() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}

    MessagePayload<MessageBallOperateDataMaybe> mPayload;
};

class MessageReceiverLifted : public MessageReceiver {
public:
    bool receive(const ksys::Message& message) override {
        return receiveImpl(message, 0x5800000, &mPayload);
    }
    void resetPayload() override {}

    MessagePayload<ksys::act::BaseProcLink> mPayload;
};

class MessageReceiverDetonateSwallowedBomb : public MessageReceiver {
public:
    bool receive(const ksys::Message& message) override {
        return receiveImpl(message, 0x8000042, &mPayload);
    }
    void resetPayload() override {}

    MessagePayload<ksys::act::BaseProcLink> mPayload;
};

class MessageReceiverDropOre : public MessageReceiver {
public:
    bool receive(const ksys::Message& message) override { return receiveImpl(message, 0x80000aa); }
    void resetPayload() override {}
};

class MessageReceiver8000045 : public MessageReceiver {
public:
    bool receive(const ksys::Message& message) override { return receiveImpl(message, 0x8000045); }
    void resetPayload() override {}
};

class MessageReceiverStopOrderMaybe : public MessageReceiver {
public:
    bool receive(const ksys::Message& message) override { return receiveImpl(message, 0x8000046); }
    void resetPayload() override {}
};

class MessageReceiverAttackHadNoEffect : public MessageReceiver {
public:
    bool receive(const ksys::Message& message) override {
        return receiveImpl(message, 0x800006e, &mPayload);
    }
    void resetPayload() override {}

    MessagePayload<ksys::act::BaseProcLink> mPayload;
};

class MessageReceiverCatchWeapon : public MessageReceiver {
public:
    MessageReceiverCatchWeapon();
    ~MessageReceiverCatchWeapon() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}

    MessageCatchWeaponPayload mPayload;
};

class MessageReceiverFollowRingCtrlMaybe : public MessageReceiver {
public:
    ~MessageReceiverFollowRingCtrlMaybe() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}

    MessageFollowRingCtrlDataMaybe mPayload;
};

class MessageReceiverFortressDance : public MessageReceiver {
public:
    ~MessageReceiverFortressDance() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}

    MessagePayload<MessageFortressDanceData> mPayload;
};

class MessageReceiverPriestBossBananaMode : public MessageReceiver {
public:
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}

    MessagePayload<MessagePriestBossBananaModeData> mPayload;
};

class MessageReceiverPriestBossSearchSlotState : public MessageReceiver {
public:
    ~MessageReceiverPriestBossSearchSlotState() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}

    MessagePayload<MessagePriestBossStateData> mPayload;
};

class MessageReceiverPriestBossIronBallCtrl : public MessageReceiver {
public:
    ~MessageReceiverPriestBossIronBallCtrl() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}

    MessagePriestBossIronBallCtrlPayload mPayload;
};

class MessageReceiverPriestBossModeChanged : public MessageReceiver {
public:
    ~MessageReceiverPriestBossModeChanged() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}

    MessagePayload<MessagePriestBossStateData> mPayload;
};

class MessageReceiverPriestBossPhaseEndState : public MessageReceiver {
public:
    ~MessageReceiverPriestBossPhaseEndState() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}

    MessagePayload<MessagePriestBossPhaseEndStateData> mPayload;
};

class MessageReceiverPriestBossCloneCtrl : public MessageReceiver {
public:
    ~MessageReceiverPriestBossCloneCtrl() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}

    MessagePayload<MessagePriestBossCloneCtrlData> mPayload;
};

class MessageReceiverPriestBossCloneBulletThrow : public MessageReceiver {
public:
    ~MessageReceiverPriestBossCloneBulletThrow() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}

    MessagePriestBossCloneBulletThrowPayload mPayload;
};

class MessageReceiverBossBattleRoomRotate : public MessageReceiver {
public:
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}

    MessagePayload<MessageBossBattleRoomRotateData> mPayload;
};

class MessageReceiverPriestBossIronBallStateMaybe : public MessageReceiver {
public:
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}

    MessagePriestBossIronBallStatePayload mPayload;
};

class MessageReceiverPullOut : public MessageReceiver {
public:
    MessageReceiverPullOut();
    ~MessageReceiverPullOut() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}

    MessagePullOutPayload mPayload;
};

class MessageReceiverLaunchUp : public MessageReceiver {
public:
    ~MessageReceiverLaunchUp() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}

    MessagePayload<MessageLaunchUpData> mPayload;
};

class MessageReceiverWolfLinkWarp : public MessageReceiver {
public:
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}

    s32 mWarpType = 0;
};

/// Attaches the actor to the sender of the message that was received.
/// @return false if the sender does not exist anymore.
bool attachToLinkedActorAsParent(MessageReceiver* receiver, ksys::act::Actor* actor);

}  // namespace uking::act
