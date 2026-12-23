#include "Game/Actor/Action/actionControlBombEffect.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

ControlBombEffect::ControlBombEffect(const InitArg& arg) : AreaActionBase(arg) {}

ControlBombEffect::~ControlBombEffect() {
    mContactLayers.freeBuffer();
}

bool ControlBombEffect::init_(sead::Heap* heap) {
    mContactLayers.tryAllocBuffer(1, heap);
    if (!mContactLayers.isBufferReady())
        return false;

    mContactLayers[0].layer = ksys::phys::ContactLayer::SensorObject;
    return true;
}

void ControlBombEffect::enter_(ksys::act::ai::InlineParamPack* params) {
    AreaActionBase::enter_(params);
}

void ControlBombEffect::leave_() {
    AreaActionBase::leave_();
}

void ControlBombEffect::loadParams_() {}

void ControlBombEffect::calc_() {
    AreaActionBase::calc_();
}

// NON_MATCHING: stack slot of the message type
bool ControlBombEffect::observeActor(const ksys::act::ActorLinkConstDataAccess& accessor) {
    if (accessor.hasProc())
        mActor->sendMessage(*accessor.getMessageTransceiverId(), ksys::MessageType(0x800000b),
                            nullptr, true);
    return false;
}

}  // namespace uking::action
