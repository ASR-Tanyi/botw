#include "KingSystem/Resource/resResourceCameraAnim.h"
#include <gsys/gsysCameraAnimation.h>
#include <gsys/gsysModelResource.h>
#include <nn/util/util_ResDic.h>
#include "KingSystem/Resource/resSystem.h"

namespace ksys::res {

struct ResExternalFile {
    const void* data;
    u64 size;
};

CameraAnim::CameraAnim() = default;

CameraAnim::~CameraAnim() = default;

void CameraAnim::onDestroy_() {
    if (mAnimation) {
        gsys::CameraAnimation::destroy(mAnimation);
        mAnimation = nullptr;
    }
    if (mModelResource) {
        auto* res_file = mModelResource->getResFile();
        gsys::ModelResource::destroy(mModelResource);
        mModelResource = nullptr;
        res_file->Unrelocate();
    }
}

bool CameraAnim::parse_(u8* data, size_t, sead::Heap* heap) {
    mModelResource =
        gsys::ModelResource::create_(gsys::ModelResource::CreateArg(data + mAllocSize), heap);

    const auto* res_file = mModelResource->getResFile();
    for (s32 i = 0; i < res_file->mExternalFileCount; ++i) {
        const auto* dic =
            reinterpret_cast<const nn::util::ResDic*>(res_file->mEmbeddedFilesDictOffset);
        const sead::SafeString name = dic ? dic->GetKey(i).data() : nullptr;
        if (name.findIndex("rtcamera") != -1) {
            mAnimFlow =
                reinterpret_cast<const ResExternalFile*>(res_file->mEmbeddedFilesOffset)[i].data;
            stubbedLogFunction();
            stubbedLogFunction();
            stubbedLogFunction();
            stubbedLogFunction();
            break;
        }
    }

    if (mAnimFlow)
        return true;

    mAnimation = gsys::CameraAnimation::create(
        mModelResource, sead::SafeString(sead::SafeString::cEmptyString), heap);
    return mAnimation != nullptr;
}

}  // namespace ksys::res
