#include "Game/Actor/AI/aiIceMakerBlock.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

IceMakerBlock::IceMakerBlock(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

IceMakerBlock::~IceMakerBlock() = default;

bool IceMakerBlock::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void IceMakerBlock::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void IceMakerBlock::leave_() {
    ksys::act::ai::Ai::leave_();
}

void IceMakerBlock::loadParams_() {
    getStaticParam(&mSubRigidStartOffset_s, "SubRigidStartOffset");
    getStaticParam(&mSubRigidEndOffset_s, "SubRigidEndOffset");
    getStaticParam(&mSubRigidExOffset_s, "SubRigidExOffset");
}

bool IceMakerBlock::handleMessage_(const ksys::Message* message) {
    if (message->getType() == ksys::MessageType(0x80000b6)) {
        mActor->setStasisFlag(ksys::act::Actor::StasisFlag(0x80));
        return true;
    }
    if (message->getType() == ksys::MessageType(0x80000b7)) {
        mActor->resetStasisFlag(ksys::act::Actor::StasisFlag(0x80));
        return true;
    }
    if (message->getType() == ksys::MessageType(0x8000004)) {
        releaseBlockFromFixed();
        return true;
    }
    return false;
}

}  // namespace uking::ai
