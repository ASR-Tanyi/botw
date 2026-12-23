#include "Game/Actor/actRefPosVibrateCheck.h"
#include "KingSystem/System/VFR.h"

namespace uking::act {

void RefPosVibrateCheck::update(const sead::Vector3f& pos) {
    const f32 delta = ksys::VFR::instance()->getDeltaFrame();
    if (mIsFull)
        updateStuckTimer(delta, pos);
    pushHistory(delta, pos);
}

}  // namespace uking::act
