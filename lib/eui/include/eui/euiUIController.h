#pragma once

#include <controller/seadMaskControllerWrapper.h>

namespace eui {

/// Controls a screen.
class UIController : public sead::MaskControllerWrapper {
    SEAD_RTTI_OVERRIDE(UIController, sead::MaskControllerWrapper)
public:
    enum PadIdx {
        PadIdx_Touch = 15,
    };

    UIController();
    ~UIController() override = default;

    sead::Controller* getController() const { return mController; }
    bool isTouchTrig() const { return isTrig(1 << PadIdx_Touch); }
    bool isTouchRelease() const { return isRelease(1 << PadIdx_Touch); }
    bool isTouchRepeat() const { return isRepeat(1 << PadIdx_Touch); }
};
static_assert(sizeof(UIController) == 0x218);

}  // namespace eui
