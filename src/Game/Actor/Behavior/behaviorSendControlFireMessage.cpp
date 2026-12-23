#include "Game/Actor/Behavior/behaviorSendControlFireMessage.h"

namespace uking::behavior {

SendControlFireMessage::SendControlFireMessage(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

SendControlFireMessage::~SendControlFireMessage() = default;

bool SendControlFireMessage::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SendControlFireMessage::enter() {}

// FIXME: implement
void SendControlFireMessage::calc() {}

void SendControlFireMessage::leave() {}

void SendControlFireMessage::loadParams() {
    getStaticParam(&mIsIgnite_s, "IsIgnite");
}

}  // namespace uking::behavior
