#include "Game/Actor/AI/aiMessageReceiveCheckBasic.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

MessageReceiveCheckBasic::MessageReceiveCheckBasic(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

MessageReceiveCheckBasic::~MessageReceiveCheckBasic() = default;

bool MessageReceiveCheckBasic::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void MessageReceiveCheckBasic::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void MessageReceiveCheckBasic::calc_() {
    ksys::act::ai::Ai::calc_();
}

void MessageReceiveCheckBasic::leave_() {
    ksys::act::ai::Ai::leave_();
}

void MessageReceiveCheckBasic::loadParams_() {}

bool MessageReceiveCheckBasic::handleMessage_(const ksys::Message* message) {
    if (message->getType() == ksys::MessageType(0x8000004)) {
        mIsMessageReceived = true;
        return true;
    }
    return false;
}

}  // namespace uking::ai
