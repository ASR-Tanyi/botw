#include "eui/euiBoxCursorNode.h"
#include "eui/euiAnimButton.h"
#include "eui/euiButtonGroup.h"
#include "eui/euiScreen.h"
#include "eui/euiUtil.h"

namespace eui {

BoxCursorNode::BoxCursorNode() = default;

BoxCursorNode::~BoxCursorNode() = default;

void BoxCursorNode::initialize(AnimButton* button, Screen* screen) {
    mButton = button;
    mScreen = screen;
    if (screen)
        screen->mBoxCursorNodes.pushBack(this);
}

void BoxCursorNode::eraseNodeFromRouteNodes(const BoxCursorNode* node) {
    for (auto& route_node : mRouteNodes) {
        if (route_node == node)
            route_node = nullptr;
    }
}

bool BoxCursorNode::isMovable(DrawTarget target) const {
    const auto* screen = mScreen;
    if (!screen->isOpened() || !screen->getButtonGroup()->IsHitTestEnabled())
        return false;
    if (!mButton->IsActive())
        return false;
    return s32(screen->getDrawTarget()) == s32(target);
}

bool BoxCursorNode::isDecidable(DrawTarget target, bool is_repeat) const {
    const auto* screen = mScreen;
    if (!screen->isOpened() || !screen->getButtonGroup()->IsHitTestEnabled())
        return false;
    if (!mButton->IsActive() || s32(screen->getDrawTarget()) != s32(target))
        return false;
    if (is_repeat && !mButton->GetFlags().isOn(ButtonBase::Flag_RepeatOn))
        return false;
    return !screen->getButtonGroup()->IsExistExcludingDown();
}

void BoxCursorNode::getPosition(sead::Vector2f* pos) const {
    GetPanePosition(pos, *mButton->GetCursorPane());
}

}  // namespace eui
