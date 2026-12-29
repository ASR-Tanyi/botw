#include "Game/Actor/Action/actionCameraRumbleLoop.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

CameraRumbleLoop::CameraRumbleLoop(const InitArg& arg) : ksys::act::ai::Action(arg) {}

void CameraRumbleLoop::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void CameraRumbleLoop::loadParams_() {
    getDynamicParam_2(&mPattern_d, "Pattern");
    getDynamicParam_2(&mPower_d, "Power");
    getDynamicParam_2(&mSideways_d, "Sideways");
    getAITreeVariable(&mCamVibId_a, "CamVibId");
}

bool CameraRumbleLoop::hasPreDeleteCb() {
    return true;
}

bool CameraRumbleLoop::handleMessage_(const ksys::Message* message) {
    if (message && message->getType() == ksys::MessageType(0x2000001)) {
        if (auto* data = static_cast<const s32*>(message->getUserData()))
            *mCamVibId_a = *data;
        return true;
    }
    return false;
}

}  // namespace uking::action
