#include "KingSystem/Camera/CameraAnimPlayer.h"
#include <gsys/gsysCameraAnimation.h>

namespace ksys {

// TODO: move this to a separate file and add the other members.
struct ResCameraAnimFlow {
    u8 _0[0x44];
    f32 frame_count;
};

inline f32 CameraAnimFlowPlayer::getFrameCount() const {
    const auto* flow = mOverriddenFlow ? mOverriddenFlow : mFlow;
    return static_cast<const ResCameraAnimFlow*>(flow)->frame_count;
}

void CameraAnimPlayer::setCurrentAnim(s32 scene_index, s32 camera_index, f32 frame) {
    if (mAnimation)
        mAnimation->setCurrentAnm(scene_index, camera_index, frame);
    else if (mFlowPlayer)
        mFlowPlayer->setFrame(frame);
}

s32 CameraAnimPlayer::searchSceneIndex(const sead::SafeString& name) const {
    if (mAnimation)
        return mAnimation->searchSceneIndex(name);
    return 0;
}

s32 CameraAnimPlayer::searchCameraIndex(s32 scene_index, const sead::SafeString& name) const {
    if (mAnimation)
        return mAnimation->searchCameraIndex(scene_index, name);
    return 0;
}

void CameraAnimPlayer::setFrame(f32 frame) {
    if (mAnimation)
        mAnimation->setFrame(frame);
    else if (mFlowPlayer)
        mFlowPlayer->setFrame(frame);
}

s32 CameraAnimPlayer::getFrameCount() const {
    if (mAnimation)
        return mAnimation->getFrameCount();
    if (mFlowPlayer)
        return mFlowPlayer->getFrameCount();
    return 0;
}

const sead::Vector3f& CameraAnimPlayer::getPos() const {
    if (mAnimation)
        return mAnimation->getPos();
    if (mFlowPlayer)
        return mFlowPlayer->getPos();
    return sead::Vector3f::zero;
}

const sead::Vector3f& CameraAnimPlayer::getAt() const {
    if (mAnimation)
        return mAnimation->getAt();
    if (mFlowPlayer)
        return mFlowPlayer->getAt();
    return sead::Vector3f::zero;
}

f32 CameraAnimPlayer::getTwist() const {
    if (mAnimation)
        return mAnimation->getTwist();
    if (mFlowPlayer)
        return mFlowPlayer->getTwist();
    return 0;
}

f32 CameraAnimPlayer::getFovy() const {
    if (mAnimation)
        return mAnimation->getFovy();
    if (mFlowPlayer)
        return mFlowPlayer->getFovy();
    return 0;
}

s32 CameraAnimPlayer::getNumScenes() const {
    return mAnimation ? mAnimation->getNumScenes() : 1;
}

s32 CameraAnimPlayer::getNumCameras(s32 scene_index) const {
    return mAnimation ? mAnimation->getNumCameras(scene_index) : 1;
}

}  // namespace ksys
