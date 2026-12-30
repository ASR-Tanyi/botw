#include "KingSystem/System/UI/ScreenBoxCursorTV.h"
#include <eui/euiAnimator.h>
#include <eui/euiBoxCursorMgr.h>
#include <eui/euiScreenMgr.h>
#include "KingSystem/System/UI/ScreenId.h"

namespace ksys::ui {

ScreenBoxCursorTV::ScreenBoxCursorTV() = default;

ScreenBoxCursorTV::~ScreenBoxCursorTV() = default;

const char* ScreenBoxCursorTV::getLayoutName_() const {
    return "Cursor_00";
}

void ScreenBoxCursorTV::onInitialize_(sead::Heap* heap) {
    auto* layout = findPartsLayout_("Pa_Cursor_00");
    if (!layout)
        return;

    mTypeAnimator = layout->tryCreateAnimatorAuto("Type", true);
    if (mTypeAnimator)
        mTypeAnimator->StopAtMin();
}

void ScreenBoxCursorTV::onOpenStart_() {
    const auto* home = eui::ScreenMgr::instance()->getScreen(ScreenId_AppHome);
    bool is_home_open = false;
    if (home && (home->isOpened() || home->isOpening()))
        is_home_open = true;

    const bool is_thin_button =
        eui::ScreenMgr::instance()->getBoxCursorMgr()->isEqualActiveNodePartsLayoutName(
            eui::DrawTarget::Tv, "PaCommonBtnThinApp_00");

    if (is_home_open || is_thin_button) {
        if (mTypeAnimator)
            mTypeAnimator->Stop(1.0);
    } else {
        if (mTypeAnimator)
            mTypeAnimator->Stop(0.0);
    }
}

}  // namespace ksys::ui
