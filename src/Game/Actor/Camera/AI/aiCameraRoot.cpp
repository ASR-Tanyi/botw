#include "Game/Actor/Camera/AI/aiCameraRoot.h"
#include "Game/Actor/Camera/actCamera.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "KingSystem/ActorSystem/Attention/actAttention.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::ai {

CameraRoot::CameraRoot(const InitArg& arg) : CameraAI(arg) {}

bool CameraRoot::initImpl_(sead::Heap* heap) {
    mFlags.set(Flag::Changeable);
    return true;
}

void CameraRoot::enterImpl_(ksys::act::ai::InlineParamPack* params) {
    mCameraType = 0x25;
    mPrevCameraType = 0x25;
    _54 = 45.0f;
    mFlags5a.makeAllZero();
    resetStateOffsets();
    setFinished();

    auto* camera = getCamera();
    if (!camera)
        return;
    auto& block = camera->getControlBlock();
    block.getFlags7f8().change(1, block.getFlags7fa().isOn(1));
    block.getFlags().set(act::CameraControlFlags::_100);
    block.getFlags().set(act::CameraControlFlags::_20000);
    block.set816(false);
}

// NON_MATCHING: mFlags5a is loaded before the stick input is checked
void CameraRoot::updateHorseRideCameraFlag() {
    ksys::act::ActorLinkConstDataAccess player;
    act::acquirePlayerActor(&player);
    if (player.hasProc() && act::PlayerBase::isRidingHorse(player)) {
        auto* attention = ksys::act::Attention::instance();
        if (!attention || !attention->hasLockOnTarget()) {
            if (!act::isCameraStickActive()) {
                if (mFlags5a.isOff(8)) {
                    if (act::isCameraPadButton13TriggeredMaybe())
                        mFlags5a.set(8);
                    return;
                }
                if (act::isCameraPadButton13HeldMaybe())
                    return;
            }
        }
    }
    mFlags5a.reset(8);
}

void CameraRoot::leaveImpl_() {
    auto* camera = getCamera();
    if (!camera)
        return;
    auto& block = camera->getControlBlock();
    block.set81c(0);
    block.getFlags7f8().reset(1);
    block.getFlags().reset(act::CameraControlFlags::_100);
    block.set816(false);
}

}  // namespace uking::ai
