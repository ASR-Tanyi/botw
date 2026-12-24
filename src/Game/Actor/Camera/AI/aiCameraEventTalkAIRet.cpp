#include "Game/Actor/Camera/AI/aiCameraEventTalkAIRet.h"
#include "Game/Actor/Camera/actCamera.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

CameraEventTalkAIRet::CameraEventTalkAIRet(const InitArg& arg) : CameraEventTalk(arg) {}

void CameraEventTalkAIRet::loadEventParamsImpl_() {
    getStaticParam(&mHeightOffset_s, "HeightOffset");
    getDynamicParam_2(&mSavePoint_d, "SavePoint");
    getDynamicParam_2(&mCount_d, "Count");
}

f32 CameraEventTalkAIRet::getHeightOffset() {
    return *mHeightOffset_s;
}

f32 CameraEventTalkAIRet::getCount() {
    return mFramesSinceChildChange == 1 ? *mCount_d : -1.0f;
}

void CameraEventTalkAIRet::initSavePoint() {
    mSavePointIdx = *mSavePoint_d;
    if (!act::isValidCameraSavePointIdxMaybe(mSavePointIdx))
        mSavePointIdx = 0;
}

void CameraEventTalkAIRet::initCameraPose() {
    if (auto* camera = getCamera())
        camera->getControlBlock().restorePose();
}

void CameraEventTalkAIRet::addManualParamsMaybe(ksys::act::ai::InlineParamPack* params) {
    params->addBool(mFramesSinceChildChange == 1, "Return", -1);
}

}  // namespace uking::ai
