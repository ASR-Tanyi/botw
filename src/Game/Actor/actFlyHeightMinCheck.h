#pragma once

#include <basis/seadTypes.h>

namespace ksys::act::ai {
class ActionBase;
}

namespace uking::act {

/// Keeps track of the lowest height a flying actor may descend to (FlyHeightMin above the ground).
class FlyHeightMinCheck {
public:
    explicit FlyHeightMinCheck(ksys::act::ai::ActionBase* action);
    virtual ~FlyHeightMinCheck();

    void loadParams();
    void reset();
    void resetOnLeave();
    void updateGroundHeight();

private:
    const f32* mFlyHeightMin_s = nullptr;
    ksys::act::ai::ActionBase* mAction;
    s32 mUpdateTimer = 0;
    f32 mMinHeight = -100.0f;
};

}  // namespace uking::act
