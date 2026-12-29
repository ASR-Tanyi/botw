#include "gsys/gsysCameraAnimation.h"
#include <basis/seadNew.h>
#include <nn/g3d/g3d_ResFile.h>
#include <nn/g3d/g3d_ResSceneAnim.h>
#include <nn/util/util_ResDic.h>
#include "gsys/gsysModelResource.h"

namespace gsys {

static s32 findIndex(const u64& dic_offset, const sead::SafeString& name) {
    const char* key = name.cstr();
    const auto* dic = reinterpret_cast<const nn::util::ResDic*>(dic_offset);
    return dic ? dic->FindIndex(key) : -1;
}

CameraAnimation* CameraAnimation::create(ModelResource* resource, const sead::SafeString&,
                                         sead::Heap* heap) {
    auto* animation = new (heap) CameraAnimation;
    animation->initialize_(resource, heap);
    return animation;
}

void CameraAnimation::initialize_(ModelResource* resource, sead::Heap* heap) {
    const auto* res_file = resource->getResFile();
    mResFile = res_file;
    const s32 num_scenes = res_file->mSceneAnimCount;
    mScenes.tryAllocBuffer(num_scenes, heap);
    for (s32 i = 0; i < num_scenes; ++i) {
        auto& scene = mScenes[i];
        const auto* res_scenes = res_file->mSceneAnims;
        scene.res = &res_scenes[i];

        const s32 num_cameras = res_scenes[i].mCameraAnimCount;
        if (num_cameras == 0)
            continue;

        scene.cameras.tryAllocBuffer(num_cameras, heap);
        for (s32 j = 0; j < num_cameras; ++j) {
            auto& camera = scene.cameras[j];
            camera = &reinterpret_cast<const nn::g3d::ResCameraAnim*>(
                res_scenes[i].mCameraAnimOffset)[j];
        }
    }
}

void CameraAnimation::destroy(CameraAnimation* animation) {
    if (animation)
        delete animation;
}

CameraAnimation::~CameraAnimation() {
    const s32 num_scenes = mResFile->mSceneAnimCount;
    for (s32 i = 0; i < num_scenes; ++i)
        mScenes[i].cameras.freeBuffer();
    mScenes.freeBuffer();
}

s32 CameraAnimation::searchSceneIndex(const sead::SafeString& name) const {
    return findIndex(mResFile->mSceneAnimDictOffset, name);
}

s32 CameraAnimation::searchCameraIndex(s32 scene_index, const sead::SafeString& name) const {
    return findIndex(mScenes[scene_index].res->mCameraAnimDictOffset, name);
}

void CameraAnimation::setCurrentAnm(s32 scene_index, s32 camera_index, f32 frame) {
    mSceneIndex = scene_index;
    mCameraIndex = camera_index;
    mFrame = -1.0;
    getCurrentCamera()->Initialize(&mResult);
    setFrame(frame);
}

s32 CameraAnimation::getFrameCount() const {
    return getCurrentCamera()->mFrameCount;
}

}  // namespace gsys
