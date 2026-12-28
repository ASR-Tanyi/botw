#include "Game/Actor/actBoneMtxHandle.h"

namespace uking::act {

BoneMtxHandle::BoneMtxHandle() = default;

BoneMtxHandle::~BoneMtxHandle() = default;

void BoneMtxHandle::setName(const sead::SafeString& name) {
    if (mIsBound)
        return;

    mName = name;
    mKey.getKey().reset();
}

gsys::BoneAccessKey* BoneMtxHandle::getKey() {
    return &mKey.getKey();
}

bool BoneMtxHandle::search(gsys::Model* model) {
    mKey.search(model, mName);
    return mKey.isValid();
}

}  // namespace uking::act
