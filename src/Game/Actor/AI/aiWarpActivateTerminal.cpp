#include "Game/Actor/AI/aiWarpActivateTerminal.h"
#include <cmath>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

WarpActivateTerminal::WarpActivateTerminal(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool WarpActivateTerminal::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void WarpActivateTerminal::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void WarpActivateTerminal::leave_() {
    ksys::act::ai::Ai::leave_();
}

void WarpActivateTerminal::loadParams_() {
    getStaticParam(&mDoLimitAngle_s, "DoLimitAngle");
    getStaticParam(&mIsAbleToReboot_s, "IsAbleToReboot");
    getStaticParam(&mIsCheckLimit_s, "IsCheckLimit");
    getStaticParam(&mIsRejectMsgForRemains_s, "IsRejectMsgForRemains");
    getMapUnitParam(&mRemainsTerminalType_m, "RemainsTerminalType");
    getMapUnitParam(&mRemainsTerminalIndex_m, "RemainsTerminalIndex");
}

inline f32 WarpActivateTerminal::getAngleFromVertical() const {
    const sead::Vector3f up = sead::Vector3f::ey;
    sead::Matrix34f home_mtx;
    mActor->getHomeMtx(&home_mtx);
    return std::acos(up.dot(home_mtx.getBase(1)));
}

bool WarpActivateTerminal::handleMessage_(const ksys::Message* message) {
    if (*mIsRejectMsgForRemains_s && isBlockedByRemainsRotation())
        return true;

    if (!*mIsCheckLimit_s || !(getAngleFromVertical() >= *mDoLimitAngle_s)) {
        if (_68.receiveAnyPlayerAttentionMessageMaybe(*message))
            return true;
    }
    return false;
}

}  // namespace uking::ai
