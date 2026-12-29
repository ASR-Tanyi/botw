#pragma once

#include "KingSystem/Resource/resResource.h"

namespace gsys {
class CameraAnimation;
class ModelResource;
}  // namespace gsys

namespace ksys::res {

/// A camera animation. This is either a g3d animation or an animation flow.
class CameraAnim : public Resource {
    SEAD_RTTI_OVERRIDE(CameraAnim, Resource)
public:
    CameraAnim();
    ~CameraAnim() override;

    void doCreate_(u8*, u32, sead::Heap*) override {}
    s32 getLoadDataAlignment() const override { return 0x2000; }
    bool needsParse() const override { return true; }
    bool m2_() override { return mAnimation != nullptr; }
    void onDestroy_() override;
    bool parse_(u8* data, size_t size, sead::Heap* heap) override;
    void m8_() override {}

    gsys::CameraAnimation* getAnimation() const { return mAnimation; }
    const void* getAnimFlow() const { return mAnimFlow; }

private:
    gsys::ModelResource* mModelResource = nullptr;
    gsys::CameraAnimation* mAnimation = nullptr;
    const void* mAnimFlow = nullptr;
};
KSYS_CHECK_SIZE_NX150(CameraAnim, 0x50);

}  // namespace ksys::res
