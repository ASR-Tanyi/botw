#include "eui/euiTraceGaugeControl.h"
#include <math/seadMathCalcCommon.h>
#include <nn/ui2d/ui2d_ControlSrc.h>
#include <nn/ui2d/ui2d_Pane.h>
#include <nn/ui2d/ui2d_ResExtUserData.h>
#include "eui/euiAnimator.h"
#include "eui/euiLayoutEx.h"

namespace eui {

namespace {

/// Gets the value of the user data of a layout or, if there is none, of its control.
void GetUserData(f32* value, const nn::ui2d::ControlSrc& src, const LayoutEx* layout,
                 const char* name) {
    const auto* data = layout->GetRootPane()->FindExtUserDataByName(name);
    if (!data)
        data = src.FindExtUserDataByName(name);
    if (data && data->GetCount() != 0)
        *value = data->GetFloatArray()[0];
}

}  // namespace

const char* TraceGaugeControl::getClassName() const {
    return "TraceGaugeControl";
}

TraceGaugeControl::TraceGaugeControl() = default;

TraceGaugeControl::TraceGaugeControl(const TraceGaugeControl& other, LayoutEx* layout,
                                     sead::Heap* heap)
    : mTracingSpeed(other.mTracingSpeed), mTracingFraction(other.mTracingFraction),
      mTracingWait(other.mTracingWait) {
    mLayout = layout;
    mName = other.mName;

    mGaugeAnim = layout->createAnimatorAuto(other.mGaugeAnim->GetTagName(), true);
    mTraceAnim = layout->createAnimatorAuto(other.mTraceAnim->GetTagName(), true);
    mGaugeAnim->SetSoundLink(false);
    mTraceAnim->SetSoundLink(false);

    if (other.mTraceColorAnim) {
        mTraceColorAnim = layout->createAnimatorAuto(other.mTraceColorAnim->GetTagName(), true);
        mTraceColorAnim->SetSoundLink(false);
    }

    if (other.mShortageAnim) {
        mShortageAnim = layout->createAnimatorAuto(other.mShortageAnim->GetTagName(), true);
        mShortageAnim->SetSoundLink(false);
    }
}

void TraceGaugeControl::initialize(const nn::ui2d::ControlSrc& src, LayoutEx* layout) {
    mLayout = layout;
    mName = layout->getUniqueName();

    mGaugeAnim = layout->createAnimatorAuto(src.FindFunctionalAnimName("GaugeRatio"), true);
    mTraceAnim = layout->createAnimatorAuto(src.FindFunctionalAnimName("TraceRatio"), true);
    mGaugeAnim->SetSoundLink(false);
    mTraceAnim->SetSoundLink(false);

    const char* color_anim = src.FindFunctionalAnimName("TraceColor");
    if (color_anim && *color_anim) {
        mTraceColorAnim = layout->tryCreateAnimatorAutoWithWarning(color_anim, true);
        if (mTraceColorAnim)
            mTraceColorAnim->SetSoundLink(false);
    }

    const char* shortage_anim = src.FindFunctionalAnimName("Shortage");
    if (shortage_anim && *shortage_anim) {
        mShortageAnim = layout->tryCreateAnimatorAutoWithWarning(shortage_anim, true);
        if (mShortageAnim)
            mShortageAnim->SetSoundLink(false);
    }

    GetUserData(&mTracingSpeed, src, layout, "TracingSpeed");
    GetUserData(&mTracingFraction, src, layout, "TracingFraction");
    GetUserData(&mTracingWait, src, layout, "TracingWait");
}

void TraceGaugeControl::Update(f32 step) {
    bool changed = false;

    const f32 value = mGaugeValue;
    const f32 prev_value = mCurrentGaugeValue;
    if (value != prev_value) {
        if (mShortageAnim) {
            f32 frame = 0.0f;
            if (value <= mEmptyThreshold)
                frame = 2.0f;
            else if (value <= mShortageThreshold)
                frame = 1.0f;
            if (frame != mShortageAnim->GetFrame())
                mShortageAnim->Stop(frame);
        }

        if (mTracingValue == mCurrentGaugeValue)
            mTracingWaitTimer = mTracingWait;
        mCurrentGaugeValue = mGaugeValue;
        if (value < prev_value) {
            applyAnimation_();
            return;
        }
        changed = true;
    }

    if (mCurrentGaugeValue != mTracingValue && mIsTracingEnabled) {
        if (mTracingWaitTimer > 0.0f) {
            sead::Mathf::chase(&mTracingWaitTimer, 0.0f, step);
            if (!changed)
                return;
        } else {
            const f32 distance = sead::Mathf::abs(mTracingValue - mCurrentGaugeValue);
            const f32 speed = sead::Mathf::max(mTracingSpeed, distance * mTracingFraction);
            sead::Mathf::chase(&mTracingValue, mCurrentGaugeValue, speed * step);
        }
        applyAnimation_();
        return;
    }

    if (changed)
        applyAnimation_();
}

void TraceGaugeControl::applyAnimation_() {
    const f32 gauge_ratio = 1.0f - mCurrentGaugeValue / 100.0f;
    const f32 trace_ratio = 1.0f - mTracingValue / 100.0f;

    if (mCurrentGaugeValue > mTracingValue) {
        mGaugeAnim->Stop(gauge_ratio * mGaugeAnim->GetFrameMax());
        mTraceAnim->Stop(trace_ratio * mTraceAnim->GetFrameMax());
        if (mTraceColorAnim)
            mTraceColorAnim->Stop(1.0f);
    } else if (mCurrentGaugeValue < mTracingValue) {
        mGaugeAnim->Stop(trace_ratio * mGaugeAnim->GetFrameMax());
        mTraceAnim->Stop(gauge_ratio * mTraceAnim->GetFrameMax());
        if (mTraceColorAnim)
            mTraceColorAnim->Stop(0.0f);
    } else {
        mGaugeAnim->Stop(gauge_ratio * mGaugeAnim->GetFrameMax());
        mTraceAnim->Stop(0.0f);
        if (mTraceColorAnim)
            mTraceColorAnim->Stop(1.0f);
    }
}

void TraceGaugeControl::setGaugeValue(f32 value) {
    if (value >= 0.0f && value <= 100.0f)
        mGaugeValue = value;
}

void TraceGaugeControl::setTracingSpeed(f32 speed) {
    if (speed >= 0.0f && speed <= 100.0f)
        mTracingSpeed = speed;
}

void TraceGaugeControl::setTracingFraction(f32 fraction) {
    if (fraction >= 0.0f && fraction <= 1.0f)
        mTracingFraction = fraction;
}

void TraceGaugeControl::setTracingValue(f32 value) {
    mTracingValue = value;
    applyAnimation_();
}

}  // namespace eui
