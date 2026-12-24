#include "Game/Actor/Camera/AI/aiCameraEventTalkAI.h"

namespace uking::ai {

CameraEventTalkAI::CameraEventTalkAI(const InitArg& arg) : CameraEventTalk(arg) {}

void CameraEventTalkAI::loadEventParamsImpl_() {
    getStaticParam(&mHeightOffset_s, "HeightOffset");
    getDynamicParam_2(&mCameraReset_d, "CameraReset");
    getDynamicParam_2(&mNoConnect_d, "NoConnect");
}

f32 CameraEventTalkAI::getHeightOffset() {
    return *mHeightOffset_s;
}

bool CameraEventTalkAI::isAutoMode() {
    return *mCameraReset_d;
}

bool CameraEventTalkAI::isNoConnect() {
    return *mNoConnect_d;
}

}  // namespace uking::ai
