#include "Game/Actor/actRefPosVibrateCheck.h"
#include "KingSystem/System/VFR.h"

namespace uking::act {

void RefPosVibrateCheck::update(const sead::Vector3f& pos) {
    const f32 delta = ksys::VFR::instance()->getDeltaFrame();
    if (mIsFull)
        updateStuckTimer(delta, pos);
    pushHistory(delta, pos);
}

// NON_MATCHING: the original has a single return block
bool RefPosVibrateCheck::isHistoryWithinSize(f32 size) const {
    return size > 0 && mIsFull &&
           sead::Mathf::max(sead::Mathf::max(mBounds.getSizeX(), mBounds.getSizeY()),
                            mBounds.getSizeZ()) < size;
}

}  // namespace uking::act
