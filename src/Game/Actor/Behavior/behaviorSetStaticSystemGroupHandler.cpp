#include "Game/Actor/Behavior/behaviorSetStaticSystemGroupHandler.h"

namespace uking::behavior {

SetStaticSystemGroupHandler::SetStaticSystemGroupHandler(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

SetStaticSystemGroupHandler::~SetStaticSystemGroupHandler() = default;

bool SetStaticSystemGroupHandler::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SetStaticSystemGroupHandler::enter() {}

void SetStaticSystemGroupHandler::calc() {}

// FIXME: implement
void SetStaticSystemGroupHandler::leave() {}

void SetStaticSystemGroupHandler::loadParams() {
    getStaticParam(&mType_s, "Type");
    getStaticParam(&mOnLeaveReset_s, "OnLeaveReset");
}

}  // namespace uking::behavior
