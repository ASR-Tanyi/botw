#include "Game/Actor/Camera/AI/aiCameraEventTalk.h"
#include "Game/Actor/Camera/actCamera.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

CameraEventTalk::CameraEventTalk(const InitArg& arg) : CameraEvent(arg) {}

void CameraEventTalk::enterEventImpl_(ksys::act::ai::InlineParamPack* params) {
    const u32 value = m44();
    _58 = value < 2 ? u8(value) : 1;
    initSavePoint();
    mLatchedTarget.reset();
    mMode = Mode::None;
    mFlags60.set(1);
    mFlags61.makeAllZero();
    mFramesSinceChildChange = 0;
    mNumTargetChanges = 0;

    auto* camera = getCamera();
    if (!camera)
        return;
    camera->getControlBlock().clearLatchedActorTarget();
    if (camera->getControlBlock().getLinkedActorTarget().hasProc())
        return;
    initCameraPose();
}

// NON_MATCHING: mMode, mFlags60 and mFramesSinceChildChange are loaded at different times
void CameraEventTalk::calcEventImpl_() {
    updateLatchedTarget();

    const Mode prev_mode = mMode;
    if (prev_mode == Mode::None)
        mMode = isAutoMode() ? Mode::Auto : Mode::Manual;
    else if (mFlags60.isOn(1))
        mMode = Mode::Auto;

    if (act::isCameraStickActive())
        mMode = Mode::Manual;

    if (mFramesSinceChildChange == 0 || mFlags60.isOn(1)) {
        if (mFramesSinceChildChange != 0xff)
            ++mFramesSinceChildChange;
    }

    if (mMode != prev_mode || mFlags60.isOn(1)) {
        switch (mMode) {
        case Mode::Auto: {
            ksys::act::ai::InlineParamPack params;
            params.addFloat(getHeightOffset(), "HeightOffset", -1);
            params.addBool(!getCurrentChild() && isNoConnect(), "NoConnect", -1);
            addAutoParamsMaybe(&params);
            changeChild("オート", &params);
            break;
        }
        case Mode::Manual: {
            ksys::act::ai::InlineParamPack params;
            params.addFloat(getHeightOffset(), "HeightOffset", -1);
            params.addFloat(getCount(), "Count", -1);
            params.addBool(!getCurrentChild() && isNoConnect(), "NoConnect", -1);
            addManualParamsMaybe(&params);
            changeChild("マニュアル", &params);
            break;
        }
        default:
            break;
        }
        mFlags60.reset(1);
    }

    auto* child = getCurrentChild();
    if (!child)
        return;
    if (child->isFinished())
        setFinished();
    else if (child->isFailed())
        setFailed();
}

void CameraEventTalk::updateLatchedTarget() {
    auto* camera = getCamera();
    if (!camera)
        return;

    auto& target = camera->getControlBlock().getLinkedActorTarget();
    if (!target.hasProc() || target == mLatchedTarget)
        return;

    mLatchedTarget = target;
    if (_58 != 0)
        mFlags60.set(1);
    if (mFlags60.isOn(1)) {
        camera->getControlBlock().latchLinkedActorTarget();
        mFlags61.set(1);
        if (mNumTargetChanges != 0xff)
            ++mNumTargetChanges;
    }
}

bool CameraEventTalk::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;

    auto* child = getCurrentChild();
    if (!child)
        return false;
    if (child->isFinished())
        return true;
    child->isFailed();
    return false;
}

bool CameraEventTalk::isNoConnect() {
    return getCount() == 0.0f;
}

}  // namespace uking::ai
