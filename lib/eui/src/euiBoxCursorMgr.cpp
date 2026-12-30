#include "eui/euiBoxCursorMgr.h"
#include <controller/seadController.h>
#include "eui/euiBoxCursorControl.h"
#include "eui/euiBoxCursorNode.h"
#include "eui/euiLayoutEx.h"
#include "eui/euiScreen.h"
#include "eui/euiScreenMgr.h"

namespace eui {

BoxCursorMgr::BoxCursorMgr() = default;

BoxCursorMgr::~BoxCursorMgr() = default;

void BoxCursorMgr::moveBoxCursor(const BoxCursorNode* node) {
    Screen* screen = node->getScreen();
    if (!screen)
        return;

    auto* control = mControls[screen->getDrawTarget()];
    if (!control)
        return;

    control->reserveActiveNode(node);
    screen->mLastBoxCursorNode = node;
}

void BoxCursorMgr::update() {
    updateDrawTarget(DrawTarget::Tv);
    updateDrawTarget(DrawTarget::Drc);
}

void BoxCursorMgr::updateDrawTarget(DrawTarget target) {
    auto* control = mControls[target];
    if (!control)
        return;

    auto* screen = control->GetLayout()->getScreen();
    const bool is_enabled = isEnabled(target);
    const bool is_closed = screen->isClosed();
    if (is_enabled) {
        if (is_closed) {
            control->updateActiveNode(target);
            if (!control->getActiveNode())
                return;
            screen->open(Screen::OpenOption_1);
        }

        if (mAction == Action::Decide || mAction == Action::DecideRepeat)
            control->decideNode(mAction == Action::DecideRepeat);
    } else if (!is_closed) {
        control->setActiveNode_(nullptr);
        screen->close(Screen::CloseOption_1);
    }
}

Screen* BoxCursorMgr::getActiveNodeScreen(DrawTarget target) {
    auto* control = mControls[target];
    return control ? control->getActiveNodeScreen() : nullptr;
}

bool BoxCursorMgr::isEqualActiveNodePartsLayoutName(DrawTarget target,
                                                    const sead::SafeString& name) const {
    const auto* control = mControls[target];
    return control ? control->isEqualActiveNodePartsLayoutName(name) : false;
}

void BoxCursorMgr::setEnable(DrawTarget target, bool enable) {
    mEnabledTargets.changeBit(target, enable);
}

void BoxCursorMgr::setAction(Action action) {
    mAction = action;
}

void BoxCursorMgr::setActionWithController(const sead::ControllerBase* controller) {
    constexpr u32 Decide = 1 << sead::Controller::cPadIdx_A;
    constexpr u32 Up =
        1 << sead::Controller::cPadIdx_Up | 1 << sead::Controller::cPadIdx_LeftStickUp;
    constexpr u32 Down =
        1 << sead::Controller::cPadIdx_Down | 1 << sead::Controller::cPadIdx_LeftStickDown;
    constexpr u32 Left =
        1 << sead::Controller::cPadIdx_Left | 1 << sead::Controller::cPadIdx_LeftStickLeft;
    constexpr u32 Right =
        1 << sead::Controller::cPadIdx_Right | 1 << sead::Controller::cPadIdx_LeftStickRight;

    Action action = Action::None;
    if (controller->isTrig(Decide))
        action = Action::Decide;
    else if (controller->isRepeat(Decide))
        action = Action::DecideRepeat;
    else if (controller->isTrigWithRepeat(Up))
        action = Action::MoveUp;
    else if (controller->isTrigWithRepeat(Down))
        action = Action::MoveDown;
    else if (controller->isTrigWithRepeat(Left))
        action = Action::MoveLeft;
    else if (controller->isTrigWithRepeat(Right))
        action = Action::MoveRight;
    setAction(action);
}

void BoxCursorMgr::eraseNodeLinks(const BoxCursorNode* node) {
    mScreenMgr->eraseBoxCursorNodeFromRouteNodes(node);
    for (auto* control : mControls) {
        if (control)
            control->clearActiveAndReservedActiveNode(node);
    }
}

void BoxCursorMgr::registerControl(DrawTarget target, BoxCursorControl* control) {
    mControls[target] = control;
}

}  // namespace eui
