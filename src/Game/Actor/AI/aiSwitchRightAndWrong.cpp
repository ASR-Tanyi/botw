#include "Game/Actor/AI/aiSwitchRightAndWrong.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

SwitchRightAndWrong::SwitchRightAndWrong(const InitArg& arg) : SwitchAI(arg) {}

SwitchRightAndWrong::~SwitchRightAndWrong() = default;

bool SwitchRightAndWrong::init_(sead::Heap* heap) {
    return SwitchAI::init_(heap);
}

void SwitchRightAndWrong::enter_(ksys::act::ai::InlineParamPack* params) {
    SwitchAI::enter_(params);
}

void SwitchRightAndWrong::leave_() {
    SwitchAI::leave_();
}

void SwitchRightAndWrong::loadParams_() {
    SwitchAI::loadParams_();
    getStaticParam(&mWaitTime_s, "WaitTime");
}

bool SwitchRightAndWrong::handleMessage_(const ksys::Message* message) {
    if (message->getType() == ksys::MessageType(0x800007f))
        _45 = true;
    if (message->getType() == ksys::MessageType(0x8000080) && !isCurrentChild("オフ待機")) {
        _46 = true;
        return true;
    }
    return false;
}

}  // namespace uking::ai
