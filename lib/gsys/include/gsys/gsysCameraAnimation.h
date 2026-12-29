#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <cstring>
#include <hostio/seadHostIONode.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

namespace nn::g3d {

class ResFile;
class ResSceneAnim;

struct CameraAnimResult {
    f32 near;
    f32 far;
    f32 aspect;
    f32 fovy;
    sead::Vector3f pos;
    /// Rotation or look-at position depending on the flags of the animation.
    sead::Vector3f at;
    f32 twist;
};

class ResCameraAnim {
public:
    void Initialize(CameraAnimResult* result) const;
    void Evaluate(CameraAnimResult* result, float frame) const;

    char mMagic[4];
    s32 mBlockOffset;
    u64 mBlockSize;
    u64 mNameOffset;
    u64 mPathOffset;
    u64 mCurveOffset;
    u64 mBaseValueOffset;
    u64 mUserDataOffset;
    u16 mFlags;
    u16 _3a;
    s32 mFrameCount;
    u8 mCurveCount;
    u8 _41;
    u16 mUserDataCount;
    u8 _44[4];
};
static_assert(sizeof(ResCameraAnim) == 0x48);

}  // namespace nn::g3d

namespace gsys {

class ModelResource;

/// Plays the camera animations of a model resource.
class CameraAnimation : public sead::hostio::Node {
public:
    /// @return nullptr if the animation could not be created.
    static CameraAnimation* create(ModelResource* resource, const sead::SafeString& name,
                                   sead::Heap* heap);
    static void destroy(CameraAnimation* animation);

    /// @return -1 if there is no such scene.
    s32 searchSceneIndex(const sead::SafeString& name) const;
    /// @return -1 if there is no such camera.
    s32 searchCameraIndex(s32 scene_index, const sead::SafeString& name) const;

    void setCurrentAnm(s32 scene_index, s32 camera_index, f32 frame);
    // 0x0000007101409748
    void setFrame(f32 frame);
    s32 getFrameCount() const;

    s32 getNumScenes() const { return mScenes.size(); }
    s32 getNumCameras(s32 scene_index) const { return mScenes[scene_index].cameras.size(); }

    const sead::Vector3f& getPos() const { return mPos; }
    const sead::Vector3f& getAt() const { return mAt; }
    const f32& getTwist() const { return mResult.twist; }
    f32 getFovy() const { return mResult.fovy; }

    void setBaseMtx(const sead::Matrix34f& mtx) { mBaseMtx = mtx; }

private:
    struct Scene {
        const nn::g3d::ResSceneAnim* res;
        sead::Buffer<const nn::g3d::ResCameraAnim*> cameras;
    };

    CameraAnimation() {
        std::memset(static_cast<void*>(&mPos), 0, sizeof(mPos) + sizeof(mAt) + sizeof(mResult));
    }
    virtual ~CameraAnimation();

    void initialize_(ModelResource* resource, sead::Heap* heap);

    const nn::g3d::ResCameraAnim* getCurrentCamera() const {
        return mScenes[mSceneIndex].cameras[mCameraIndex];
    }

    sead::Buffer<Scene> mScenes;
    const nn::g3d::ResFile* mResFile;
    s32 mSceneIndex = -1;
    s32 mCameraIndex = -1;
    f32 mFrame = -1.0;
    sead::Vector3f mPos;
    sead::Vector3f mAt;
    nn::g3d::CameraAnimResult mResult;
    sead::Matrix34f mBaseMtx = sead::Matrix34f::ident;
};

}  // namespace gsys
