#include "Game/Actor/Action/actionShelterFromRain.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/Utils/Thread/MessageAck.h"

namespace uking::action {

ShelterFromRain::ShelterFromRain(const InitArg& arg) : AreaActionBase(arg) {}

ShelterFromRain::~ShelterFromRain() {
    mContactLayers.freeBuffer();
}

bool ShelterFromRain::init_(sead::Heap* heap) {
    mContactLayers.tryAllocBuffer(1, heap);
    mContactLayers[0].layer = ksys::phys::ContactLayer::SensorNPC;
    return true;
}

void ShelterFromRain::enter_(ksys::act::ai::InlineParamPack* params) {
    AreaActionBase::enter_(params);
}

void ShelterFromRain::leave_() {
    AreaActionBase::leave_();
}

void ShelterFromRain::loadParams_() {
    getMapUnitParam(&mShelterFromRainTagType_m, "ShelterFromRainTagType");
}

void ShelterFromRain::calc_() {
    AreaActionBase::calc_();
    mIsMessageSent = false;
}

bool ShelterFromRain::handleAck_(const ksys::MessageAck* message) {
    if (message && message->getType() == ksys::MessageType(0x8000075) &&
        message->isDestinationValid() && message->isSuccess()) {
        mIsOccupied = true;
        return true;
    }
    return false;
}

bool ShelterFromRain::observeActor(const ksys::act::ActorLinkConstDataAccess& accessor) {
    ksys::act::BaseProcLink link;
    ksys::act::ActorLinkConstDataAccess npc;
    if (!accessor.linkAcquire(&link) || !ksys::act::acquireActor(&link, &npc))
        return false;
    if (mIsOccupied || mIsMessageSent)
        return false;
    if (!npc.isNPCProfile() || act::isNpcWithFlagBit40000(npc))
        return false;

    const bool is_riding = npc.isRidingMaybe();
    switch (*mShelterFromRainTagType_m) {
    case 0:
        break;
    case 1:
        if (is_riding)
            return false;
        break;
    case 2:
        if (!is_riding)
            return false;
        break;
    default:
        return false;
    }

    mIsMessageSent = true;
    mShelterMtx = mActor->getMtx();
    sendMessage(*npc.getMessageTransceiverId(), ksys::MessageType(0x8000075), &mShelterMtx);
    return false;
}

bool ShelterFromRain::handleMessage_(const ksys::Message* message) {
    if (message && message->getType() == ksys::MessageType(0x8000076)) {
        mIsOccupied = false;
        return true;
    }
    return false;
}

}  // namespace uking::action
