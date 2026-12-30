#include "KingSystem/System/UI/DemoAnim.h"
#include <eui/euiAnimator.h>
#include <math/seadMathCalcCommon.h>

namespace ksys::ui {

void updateDemoAnimators(f32 length, f32 frame, eui::Animator* open_animator,
                         eui::Animator* close_animator, eui::Animator* loop_animator) {
    if (length <= 0.0f || !open_animator)
        return;

    f32 open_length = open_animator->GetFrameMax();
    f32 close_length = (close_animator ? close_animator : open_animator)->GetFrameMax();

    const f32 total_length = open_length + close_length;
    if (total_length > length) {
        const f32 excess = total_length - length;
        if (close_animator) {
            close_length -= excess;
            if (close_length < 0.0f) {
                open_length += close_length;
                close_length = 0.0f;
            }
        } else {
            open_length += excess * -0.5f;
            close_length = open_length;
        }
    }

    if (frame < 0.0f)
        frame = 0.0f;
    else if (frame > length)
        frame = length;

    if (frame < open_length) {
        open_animator->Stop(frame);
    } else if (length - frame < close_length) {
        const f32 close_frame = frame - (length - close_length);
        if (close_animator)
            close_animator->Stop(close_frame);
        else
            open_animator->Stop(close_length - close_frame);
    } else {
        open_animator->StopAtMax();
        if (loop_animator && !loop_animator->IsEnabled())
            loop_animator->PlayAuto(1.0f);
    }
}

}  // namespace ksys::ui
