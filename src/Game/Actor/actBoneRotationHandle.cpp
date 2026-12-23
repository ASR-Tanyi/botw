#include "Game/Actor/actBoneRotationHandle.h"

namespace uking::act {

BoneRotationHandle::BoneRotationHandle() = default;

BoneRotationHandle::~BoneRotationHandle() = default;

void BoneRotationHandle::setAxesMaybe(bool x, bool y, bool z) {}

void BoneRotationHandle::setName(const sead::SafeString& name) {
    if (mIsBound)
        return;

    mName = name;
    mKey.getKey().reset();
}

gsys::BoneAccessKey* BoneRotationHandle::getKey() {
    return &mKey.getKey();
}

bool BoneRotationHandle::search(gsys::Model* model) {
    mKey.search(model, mName);
    if (!mKey.isValid())
        return false;
    mHasBaseRotation = false;
    return true;
}

}  // namespace uking::act
