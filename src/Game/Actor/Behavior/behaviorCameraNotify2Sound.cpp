#include "Game/Actor/Behavior/behaviorCameraNotify2Sound.h"

namespace uking::behavior {

CameraNotify2Sound::CameraNotify2Sound(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

bool CameraNotify2Sound::init_(sead::Heap* heap) {
    const u32 state = *mCameraStateNotify2Sound_s;
    _30 = state < 4 ? state : 0;
    return true;
}

// FIXME: implement
void CameraNotify2Sound::enter() {}

// FIXME: implement
void CameraNotify2Sound::leave() {}

void CameraNotify2Sound::loadParams() {
    getStaticParam(&mCameraStateNotify2Sound_s, "CameraStateNotify2Sound");
}

}  // namespace uking::behavior
