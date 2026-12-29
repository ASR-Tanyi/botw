#include "Game/Actor/AI/aiMessageReceiveCheck.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

MessageReceiveCheck::MessageReceiveCheck(const InitArg& arg) : MessageReceiveCheckBasic(arg) {}

MessageReceiveCheck::~MessageReceiveCheck() = default;

bool MessageReceiveCheck::init_(sead::Heap* heap) {
    return MessageReceiveCheckBasic::init_(heap);
}

void MessageReceiveCheck::enter_(ksys::act::ai::InlineParamPack* params) {
    MessageReceiveCheckBasic::enter_(params);
}

void MessageReceiveCheck::calc_() {
    MessageReceiveCheckBasic::calc_();
}

void MessageReceiveCheck::leave_() {
    MessageReceiveCheckBasic::leave_();
}

void MessageReceiveCheck::loadParams_() {
    MessageReceiveCheckBasic::loadParams_();
    getStaticParam(&mMsgType_s, "MsgType");
}

bool MessageReceiveCheck::handleMessage_(const ksys::Message* message) {
    switch (*mMsgType_s) {
    case 0:
        return _48.receive(*message);
    case 1:
        if (message->getType() == ksys::MessageType(0x8000004)) {
            mIsMessageReceived = true;
            return true;
        }
        break;
    }
    return false;
}

}  // namespace uking::ai
