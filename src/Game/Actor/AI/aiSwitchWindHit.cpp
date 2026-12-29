#include "Game/Actor/AI/aiSwitchWindHit.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

SwitchWindHit::SwitchWindHit(const InitArg& arg) : SwitchAI(arg) {}

SwitchWindHit::~SwitchWindHit() = default;

bool SwitchWindHit::init_(sead::Heap* heap) {
    return SwitchAI::init_(heap);
}

void SwitchWindHit::enter_(ksys::act::ai::InlineParamPack* params) {
    SwitchAI::enter_(params);
}

void SwitchWindHit::leave_() {
    SwitchAI::leave_();
}

void SwitchWindHit::loadParams_() {
    SwitchAI::loadParams_();
    getStaticParam(&mWaitTime_s, "WaitTime");
}

bool SwitchWindHit::handleMessage_(const ksys::Message* message) {
    if (!isCurrentChild("オフ待機") && message->getType() == ksys::MessageType(0x8000080)) {
        _46 = true;
        return true;
    }
    return false;
}

}  // namespace uking::ai
