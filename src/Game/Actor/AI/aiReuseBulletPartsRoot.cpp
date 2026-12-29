#include "Game/Actor/AI/aiReuseBulletPartsRoot.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

ReuseBulletPartsRoot::ReuseBulletPartsRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ReuseBulletPartsRoot::~ReuseBulletPartsRoot() = default;

bool ReuseBulletPartsRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void ReuseBulletPartsRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void ReuseBulletPartsRoot::calc_() {
    ksys::act::ai::Ai::calc_();
}

void ReuseBulletPartsRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void ReuseBulletPartsRoot::loadParams_() {}

bool ReuseBulletPartsRoot::handleMessage_(const ksys::Message* message) {
    if (message->getType() == ksys::MessageType(0x3000007)) {
        disappearAndSleepOrDelete();
        return true;
    }
    if (_38.receive(*message)) {
        _88 = true;
        return true;
    }
    return false;
}

}  // namespace uking::ai
