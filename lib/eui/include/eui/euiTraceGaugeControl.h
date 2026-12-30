#pragma once

#include "eui/euiControlBase.h"

namespace sead {
class Heap;
}

namespace nn::ui2d {
class ControlSrc;
}

namespace eui {

class Animator;

/// A gauge whose previous value slowly catches up with the current value.
class TraceGaugeControl : public ControlBase {
public:
    const char* getClassName() const override;
    NN_RUNTIME_TYPEINFO(ControlBase)

    TraceGaugeControl();
    TraceGaugeControl(const TraceGaugeControl& other, LayoutEx* layout, sead::Heap* heap);
    ~TraceGaugeControl() override = default;

    void initialize(const nn::ui2d::ControlSrc& src, LayoutEx* layout);
    void Update(f32 step) override;

    // The values are percentages.
    void setGaugeValue(f32 value);
    void setTracingSpeed(f32 speed);
    void setTracingFraction(f32 fraction);
    void setTracingValue(f32 value);

private:
    void applyAnimation_();

    /* 0x28 */ Animator* mGaugeAnim = nullptr;
    /* 0x30 */ Animator* mTraceAnim = nullptr;
    /* 0x38 */ Animator* mTraceColorAnim = nullptr;
    /* 0x40 */ Animator* mShortageAnim = nullptr;
    /* 0x48 */ f32 mGaugeValue = 100.0f;
    /* 0x4c */ f32 mCurrentGaugeValue = 100.0f;
    /* 0x50 */ f32 mTracingValue = 100.0f;
    /// The minimum speed.
    /* 0x54 */ f32 mTracingSpeed = 2.0f;
    /// The speed relative to the distance between the two values.
    /* 0x58 */ f32 mTracingFraction = 0.0f;
    /* 0x5c */ f32 mShortageThreshold = 20.0f;
    /* 0x60 */ f32 mEmptyThreshold = 0.0f;
    /* 0x64 */ f32 mTracingWaitTimer = 0.0f;
    /* 0x68 */ f32 mTracingWait = 0.0f;
    /* 0x6c */ bool mIsTracingEnabled = true;
};
static_assert(sizeof(TraceGaugeControl) == 0x70);

}  // namespace eui
