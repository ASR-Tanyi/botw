#include "Game/Actor/Camera/AI/aiCameraBow.h"

namespace uking::ai {

CameraBow::CameraBow(const InitArg& arg) : CameraAI(arg) {}

bool CameraBow::initImpl_(sead::Heap* heap) {
    mFlags.set(Flag::Changeable);
    return true;
}

}  // namespace uking::ai
