#include "Game/Actor/Camera/AI/aiCameraTool.h"

namespace uking::ai {

CameraTool::CameraTool(const InitArg& arg) : CameraAI(arg) {}

bool CameraTool::initImpl_(sead::Heap* heap) {
    mFlags.set(Flag::Changeable);
    return true;
}

}  // namespace uking::ai
