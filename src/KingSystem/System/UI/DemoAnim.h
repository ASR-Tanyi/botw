#pragma once

#include <basis/seadTypes.h>

namespace eui {
class Animator;
}

namespace ksys::ui {

/// Plays the animations of a layout that is displayed for a part of a demo.
/// @param length  The number of frames that the layout is displayed.
/// @param frame  The number of frames since the layout was opened.
void updateDemoAnimators(f32 length, f32 frame, eui::Animator* open_animator,
                         eui::Animator* close_animator, eui::Animator* loop_animator);

}  // namespace ksys::ui
