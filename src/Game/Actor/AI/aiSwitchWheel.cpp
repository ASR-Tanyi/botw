#include "Game/Actor/AI/aiSwitchWheel.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

SwitchWheel::SwitchWheel(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SwitchWheel::~SwitchWheel() = default;

bool SwitchWheel::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SwitchWheel::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void SwitchWheel::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SwitchWheel::loadParams_() {
    getStaticParam(&mRotateStartRad_s, "RotateStartRad");
    getStaticParam(&mRotateEndRad_s, "RotateEndRad");
    getStaticParam(&mReverseEndRad_s, "ReverseEndRad");
    getStaticParam(&mReverseStartRad_s, "ReverseStartRad");
    getStaticParam(&mIsAbleToReverse_s, "IsAbleToReverse");
    getMapUnitParam(&mRotAxis_m, "RotAxis");
}

bool SwitchWheel::handleMessage_(const ksys::Message* message) {
    if (message->getType() == ksys::MessageType(0x3000003) && !isCurrentChild("待機")) {
        changeChild("待機");
        return true;
    }
    return false;
}

}  // namespace uking::ai
