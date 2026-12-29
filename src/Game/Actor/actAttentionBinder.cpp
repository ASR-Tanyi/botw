#include "Game/Actor/actAttentionBinder.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actMessageReceiver.h"
#include "KingSystem/ActorSystem/Attention/actActorAttention.h"
#include "KingSystem/ActorSystem/Attention/actAttClient.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Sound/sndUtil.h"

namespace uking::act {

bool AttentionBinder::receive(const ksys::Message& message) {
    if (message.getType() != ksys::MessageType(mActionCode))
        return false;

    mSender = getPlayerLink();
    auto* data = static_cast<const bool*>(message.getUserData());
    _38 = data ? *data : false;
    setReceived(message);
    return true;
}

bool AttentionBinder::receiveAnyPlayerAttentionMessageMaybe(const ksys::Message& message) {
    if (s32(message.getType()) >= 0x1800000 && s32(message.getType()) < 0x180002a) {
        mSender = getPlayerLink();
        setReceived(message);
        return true;
    }
    return false;
}

void RearmingAttentionBinder::selectActionCodeFromClients(ksys::act::Actor* actor) {
    if (mActionCode != u32(ksys::act::AttActionCode::Dummy))
        return;

    const auto* attention = actor->getAttention();
    if (!attention)
        return;

    for (s32 i = 0; i < attention->getNumClients(); ++i) {
        const auto* client = attention->getClient(i);
        if (!client->isEnabled())
            continue;

        const ksys::act::AttActionCode code = client->getActionCode();
        switch (code) {
        case ksys::act::AttActionCode::Pick:
        case ksys::act::AttActionCode::Catch:
        case ksys::act::AttActionCode::CheckCatch:
        case ksys::act::AttActionCode::CatchWeapon:
        case ksys::act::AttActionCode::Skin:
        case ksys::act::AttActionCode::Buy:
        case ksys::act::AttActionCode::Display:
        case ksys::act::AttActionCode::DisplayBow:
        case ksys::act::AttActionCode::DisplayShield:
        case ksys::act::AttActionCode::PickUp:
        case ksys::act::AttActionCode::PullOut:
            mActionCode = u32(code);
            return;
        default:
            break;
        }
    }
}

bool RearmingAttentionBinder::receiveItemMessage(const ksys::Message* message,
                                                 ksys::act::Actor* actor, ksys::act::Actor* item) {
    if (item)
        return handleGetItemDemo(message, actor, item);
    return handleGetItemDemo(message, actor, actor);
}

bool RearmingAttentionBinder::handleGetItemDemo(const ksys::Message* message,
                                                ksys::act::Actor* actor, ksys::act::Actor* item) {
    if (!item || !receive(*message))
        return false;

    if (!itemCanGetPouch(item) && !itemCanNotGetPouch(item) &&
        !ksys::act::hasTag(item, 0xf2bc0087)) {
        if (ksys::act::hasTag(item, 0xf21f135))
            ksys::snd::emitActorGetDemoSound(item->getName());
        return true;
    }

    bool x = false;
    switch (ksys::act::AttActionCode(mActionCode)) {
    case ksys::act::AttActionCode::Buy:
        sendMessageToForSaleLinkTarget(actor, item);
        mIsSold = true;
        return true;
    case ksys::act::AttActionCode::Pick:
        x = _38 == 1;
        break;
    default:
        break;
    }
    if (triggerGetItemDemo(item, x, true))
        mIsDemoStarted = true;
    return true;
}

void attachToLinkedActorAndResetCarriedState(MessageReceiver* receiver, ksys::act::Actor* actor) {
    attachToLinkedActorAsParent(receiver, actor);
    ai::resetCarriedStateMaybe(actor);
}

}  // namespace uking::act
