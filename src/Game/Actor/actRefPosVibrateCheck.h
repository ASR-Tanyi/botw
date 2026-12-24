#pragma once

#include <container/seadSafeArray.h>
#include <math/seadBoundBox.h>
#include <math/seadVector.h>
#include "Game/Actor/aiSharedAITreeVariable.h"

namespace uking::act {

/// Remembers the last positions of an actor to find out whether it is stuck (moving back and
/// forth).
class RefPosVibrateCheck {
public:
    void setMemoryStep(f32 step) {
        if (step > 0)
            mMemoryStep = step;
    }

    void setCheckFrame(f32 frame) {
        if (frame > 0)
            mCheckFrame = frame;
    }

    void reset() {
        mTimer = mCheckFrame;
        mNumPositions = 0;
        _80 = 0;
        mBounds.setUndef();
        mIsFull = false;
    }

    void update(const sead::Vector3f& pos);

    bool hasStuckTimerEnded() const { return mTimer <= 0; }
    bool isStuck(f32 size) const { return hasStuckTimerEnded() || isHistoryWithinSize(size); }

private:
    void updateStuckTimer(f32 delta, const sead::Vector3f& pos);
    void pushHistory(f32 delta, const sead::Vector3f& pos);
    bool isHistoryWithinSize(f32 size) const;

    sead::SafeArray<sead::Vector3f, 10> mPositions;
    f32 mTimer = 10.0f;
    s32 mNumPositions = 0;
    f32 _80 = 0;
    f32 mMemoryStep = 1.0f;
    f32 mCheckFrame = 10.0f;
    bool mIsFull = false;
    sead::BoundBox3f mBounds;
};

}  // namespace uking::act

namespace uking::action {

class RefPosVibrateChecker : public SharedAITreeVariableBaseMaybe, public act::RefPosVibrateCheck {
    SEAD_RTTI_OVERRIDE(RefPosVibrateChecker, SharedAITreeVariableBaseMaybe)
public:
    using Value = act::RefPosVibrateCheck;

    s32 ref_count = 0;
};

using SharedRefPosVibrateChecker = SharedAITreeVariable<RefPosVibrateChecker>;

}  // namespace uking::action
