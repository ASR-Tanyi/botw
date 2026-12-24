#include "KingSystem/ActorSystem/actBoneHandleBase.h"

namespace ksys::act {

BoneHandleBase::BoneHandleBase() = default;

void BoneHandleBase::applyAll(BoneHandleBase* list, gsys::Model* model) {
    for (auto* handle = list; handle; handle = handle->mNext)
        handle->applyMaybe(model);
}

bool BoneHandleBase::unbind(BoneHandleBase** list) {
    if (!mIsBound && !mNext && !mPrev && *list != this)
        return false;

    if (*list == this)
        *list = mNext;
    if (mNext)
        mNext->mPrev = mPrev;
    if (mPrev)
        mPrev->mNext = mNext;
    mPrev = nullptr;
    mNext = nullptr;
    mIsBound = false;
    return true;
}

}  // namespace ksys::act
