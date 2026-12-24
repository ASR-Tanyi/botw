#pragma once

#include <basis/seadTypes.h>
#include "Game/Actor/aiSharedAITreeVariable.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// Finds out whether an actor keeps turning left and right.
class RefVelRotVibrateCheck {
public:
    void init(f32 check_frame, s32 max_count);
    void reset();
    void update(ksys::act::Actor* actor);

    bool isVibrating() const { return mCount <= 0; }

private:
    f32 mCheckFrame = 5.0f;
    f32 mTimer = 5.0f;
    s32 mMaxCount = 5;
    /// The number of direction changes that are left.
    s32 mCount = 5;
    /// 0: not turning, 1: positive direction, 2: negative direction
    s8 mDirection = 0;
};

}  // namespace uking::act

namespace uking::ai {

class RefVelRotVibrateCheckerforAI : public SharedAITreeVariableBaseMaybe,
                                     public act::RefVelRotVibrateCheck {
    SEAD_RTTI_OVERRIDE(RefVelRotVibrateCheckerforAI, SharedAITreeVariableBaseMaybe)
public:
    s32 ref_count = 0;
};

using SharedRefVelRotVibrateChecker = SharedAITreeVariable<RefVelRotVibrateCheckerforAI>;

}  // namespace uking::ai
