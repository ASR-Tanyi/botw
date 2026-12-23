#include "KingSystem/ActorSystem/actBoneHandle.h"

namespace ksys::act {

BoneHandle::BoneHandle() = default;

void BoneHandle::setName(const sead::SafeString& name) {
    if (mIsBound)
        return;

    mName = name;
    mKey.getKey().reset();
}

bool BoneHandle::search(gsys::Model* model) {
    mKey.search(model, mName);
    return mKey.isValid();
}

gsys::BoneAccessKey* BoneHandle::getKey() {
    return &mKey.getKey();
}

}  // namespace ksys::act
