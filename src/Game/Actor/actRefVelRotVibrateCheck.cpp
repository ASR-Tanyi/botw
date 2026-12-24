#include "Game/Actor/actRefVelRotVibrateCheck.h"
#include <math/seadMathCalcCommon.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/VFR.h"

namespace uking::act {

void RefVelRotVibrateCheck::update(ksys::act::Actor* actor) {
    mTimer -= ksys::VFR::instance()->getDeltaFrame();

    s8 direction = 0;
    if (!actor || (actor->getAngVelocity().y <= 0.0006f && actor->getAngVelocity().y >= -0.0006f)) {
        mCount = mMaxCount;
        mTimer = mCheckFrame;
    } else {
        direction = actor->getAngVelocity().y >= 0 ? 1 : 2;
        if (direction != mDirection) {
            if (mDirection != 0) {
                const s32 count = mCount - 1;
                mCount = count < 0 ? 0 : count;
            }
            mTimer = mCheckFrame;
        }
    }

    if (mTimer <= 0) {
        mTimer = mCheckFrame;
        mCount = mMaxCount;
    }
    mDirection = direction;
}

void RefVelRotVibrateCheck::reset() {
    mCount = mMaxCount;
    mDirection = 0;
    mTimer = mCheckFrame;
}

void RefVelRotVibrateCheck::init(f32 check_frame, s32 max_count) {
    mCheckFrame = check_frame;
    mDirection = 0;
    mCount = mMaxCount = max_count;
    mTimer = mCheckFrame;
}

}  // namespace uking::act
