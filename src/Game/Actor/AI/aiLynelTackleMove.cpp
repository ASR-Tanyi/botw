#include "Game/Actor/AI/aiLynelTackleMove.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

LynelTackleMove::LynelTackleMove(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LynelTackleMove::~LynelTackleMove() = default;

bool LynelTackleMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void LynelTackleMove::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void LynelTackleMove::leave_() {
    ksys::act::ai::Ai::leave_();
}

void LynelTackleMove::loadParams_() {
    getStaticParam(&mThroughDist_s, "ThroughDist");
    getStaticParam(&mCloseEndAngle_s, "CloseEndAngle");
    getStaticParam(&mCloseEndDist_s, "CloseEndDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool LynelTackleMove::isFinished() const {
    return mFlags.isOn(Flag::Finished) ||
           (isCurrentChild("通り過ぎ") && getCurrentChild()->isFinished());
}

bool LynelTackleMove::isFailed() const {
    return mFlags.isOn(Flag::Failed) || getCurrentChild()->isFailed();
}

bool LynelTackleMove::isChangeable() const {
    return false;
}

bool LynelTackleMove::handleMessage_(const ksys::Message* message) {
    if (message->getType() == ksys::MessageType(0x3000003))
        disablePlayerAndRagdollContact();
    else if (message->getType() == ksys::MessageType(0x3000004))
        enablePlayerAndRagdollContact();
    return false;
}

}  // namespace uking::ai
