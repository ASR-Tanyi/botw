#include "Game/Actor/Camera/AI/aiCameraEventReturnSavePoint.h"
#include "Game/Actor/Camera/actCamera.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

CameraEventReturnSavePoint::CameraEventReturnSavePoint(const InitArg& arg) : CameraEvent(arg) {}

void CameraEventReturnSavePoint::enterEventImpl_(ksys::act::ai::InlineParamPack* params) {
    auto* camera = getCamera();
    if (camera && camera->getControlBlock().getSnapshot().isValid()) {
        switch (camera->getControlBlock().getSnapshot().state) {
        case 0: {
            ksys::act::ai::InlineParamPack child_params;
            child_params.addFloat(*mCount_d, "Count", -1);
            child_params.addFloat(0.1f, "Cushion", -1);
            child_params.addBool(false, "StartCalcOnly", -1);
            child_params.addBool(true, "CollisionInterpolateSkip", -1);
            child_params.addInt(*mReviseMode_d, "ReviseModeRunning", -1);
            child_params.addInt(*mReviseMode_d, "ReviseModeEnd", -1);
            child_params.addFloat(0.0f, "LatShiftRange", -1);
            child_params.addFloat(0.0f, "LngShiftRange", -1);
            child_params.addInt(-1, "ActorIgnoringCollision", -1);
            changeChild("デフォルト", &child_params);
            return;
        }
        case 1: {
            ksys::act::ai::InlineParamPack child_params;
            child_params.addInt(mSavePointIdx, "SavePoint", -1);
            child_params.addFloat(*mCount_d, "Count", -1);
            changeChild("会話", &child_params);
            return;
        }
        default:
            break;
        }
    }
    changeChild("エラー");
}

void CameraEventReturnSavePoint::calcEventImpl_() {
    auto* child = getCurrentChild();
    if (!child || child->isFinished() || child->isFailed())
        setFinished();
}

void CameraEventReturnSavePoint::loadEventParamsImpl_() {
    getStaticParam(&mSavePoint_s, "SavePoint");
    getDynamicParam_2(&mReviseMode_d, "ReviseMode");
    getDynamicParam_2(&mCount_d, "Count");
    getDynamicParam_2(&mCollisionInterpolateSkip_d, "CollisionInterpolateSkip");
}

}  // namespace uking::ai
