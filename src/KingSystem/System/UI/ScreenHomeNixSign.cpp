#include "KingSystem/System/UI/ScreenHomeNixSign.h"

namespace ksys::ui {

ScreenHomeNixSign::ScreenHomeNixSign() = default;

void ScreenHomeNixSign::onOpenStart_() {
    mTime = 0.0;
}

void ScreenHomeNixSign::onUpdate_() {
    if (!isOpened())
        return;

    if (mTime < 30.0f)
        mTime += getAnimationStep_();
    else
        close(CloseOption_1);
}

}  // namespace ksys::ui
