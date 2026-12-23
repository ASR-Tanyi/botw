#include "Game/Actor/Action/actionAreaBottomTag.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

AreaBottomTag::AreaBottomTag(const InitArg& arg) : AreaActionBase(arg) {}

AreaBottomTag::~AreaBottomTag() {
    mContactLayers.freeBuffer();
}

bool AreaBottomTag::init_(sead::Heap* heap) {
    mContactLayers.tryAllocBuffer(7, heap);
    if (!mContactLayers.isBufferReady())
        return false;

    mContactLayers[0].layer = ksys::phys::ContactLayer::SensorObject;
    mContactLayers[1].layer = ksys::phys::ContactLayer::SensorSmallObject;
    mContactLayers[2].layer = ksys::phys::ContactLayer::SensorPlayer;
    mContactLayers[3].layer = ksys::phys::ContactLayer::SensorEnemy;
    mContactLayers[5].layer = ksys::phys::ContactLayer::SensorHorse;
    mContactLayers[4].layer = ksys::phys::ContactLayer::SensorNPC;
    mContactLayers[6].layer = ksys::phys::ContactLayer::SensorQueryOnly;
    return true;
}

void AreaBottomTag::enter_(ksys::act::ai::InlineParamPack* params) {
    AreaActionBase::enter_(params);
}

void AreaBottomTag::leave_() {
    AreaActionBase::leave_();
}

void AreaBottomTag::loadParams_() {}

void AreaBottomTag::calc_() {
    AreaActionBase::calc_();
}

// NON_MATCHING: stack slot of the message type
bool AreaBottomTag::observeActor(const ksys::act::ActorLinkConstDataAccess& accessor) {
    if (accessor.hasProc()) {
        mActor->sendMessage(*accessor.getMessageTransceiverId(), ksys::MessageType(0x3000007),
                            nullptr, true);
    }
    return false;
}

}  // namespace uking::action
