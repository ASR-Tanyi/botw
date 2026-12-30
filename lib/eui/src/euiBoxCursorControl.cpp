#include "eui/euiBoxCursorControl.h"
#include <limits>
#include <math/seadBoundBox.h>
#include <math/seadMathCalcCommon.h>
#include <nn/ui2d/ui2d_ControlSrc.h>
#include <nn/ui2d/ui2d_Pane.h>
#include "eui/euiAnimButton.h"
#include "eui/euiBoxCursorMgr.h"
#include "eui/euiBoxCursorNode.h"
#include "eui/euiLayoutEx.h"
#include "eui/euiScreen.h"
#include "eui/euiScreenMgr.h"
#include "eui/euiUtil.h"

namespace eui {

namespace {

/// @return an angle that is in the range [-pi, pi).
f32 NormalizeAngle(f32 angle) {
    const f32 pi2 = sead::Mathf::pi2();
    angle -= sead::Mathf::floor(angle * (1.0f / pi2)) * pi2;
    if (angle >= pi2)
        angle = 0.0f;
    if (angle >= sead::Mathf::pi())
        angle -= pi2;
    return angle;
}

}  // namespace

const char* BoxCursorControl::getClassName() const {
    return "BoxCursorControl";
}

BoxCursorControl::BoxCursorControl() = default;

BoxCursorControl::~BoxCursorControl() {
    auto* screen = mLayout->getScreen();
    screen->getScreenMgr()->getBoxCursorMgr()->registerControl(screen->getDrawTarget(), nullptr);
}

void BoxCursorControl::initialize(const nn::ui2d::ControlSrc& src, LayoutEx* layout) {
    mLayout = layout;
    const char* top_left = src.FindFunctionalPaneName("TopLeft");
    mTopLeftPane = layout->GetRootPane()->FindPaneByName(top_left, true);
    const char* top_right = src.FindFunctionalPaneName("TopRight");
    mTopRightPane = layout->GetRootPane()->FindPaneByName(top_right, true);
    const char* bottom_left = src.FindFunctionalPaneName("BottomLeft");
    mBottomLeftPane = layout->GetRootPane()->FindPaneByName(bottom_left, true);
    const char* bottom_right = src.FindFunctionalPaneName("BottomRight");
    mBottomRightPane = layout->GetRootPane()->FindPaneByName(bottom_right, true);

    auto* screen = mLayout->getScreen();
    screen->getScreenMgr()->getBoxCursorMgr()->registerControl(screen->getDrawTarget(), this);
    mLayout->getScreen()->mFlags.set(Screen::Flag_HasBoxCursor);
}

void BoxCursorControl::Update(f32 step) {
    auto* screen = mLayout->getScreen();
    const DrawTarget target = screen->getDrawTarget();
    auto* mgr = screen->getScreenMgr()->getBoxCursorMgr();
    if (!mgr->isEnabled(target))
        return;

    if (!mActiveNode || !mActiveNode->isMovable(target))
        selectActiveNode_();

    if (!mActiveNode) {
        setActiveNode_(nullptr);
        screen->close(Screen::CloseOption_1);
        return;
    }

    if (mReservedActiveNode) {
        if (mReservedActiveNode->isMovable(target))
            setActiveNode_(mReservedActiveNode);
        mReservedActiveNode = nullptr;
    }

    const auto action = mgr->getAction();
    if (action >= BoxCursorMgr::Action::MoveUp)
        moveNode_(action - BoxCursorMgr::Action::MoveUp);

    sead::BoundBox2f bound;
    CalcPaneBoundBox(&bound, *mActiveNode->getButton()->GetCursorPane());
    mActiveNode->getScreen()->adjstBoxCursor(&bound, mActiveNode);

    const f32 left = bound.getMin().x;
    const f32 top = bound.getMax().y;
    const f32 right = bound.getMax().x;
    const f32 bottom = bound.getMin().y;
    mTopLeftPane->SetTranslate(left, top, 0.0f);
    mTopRightPane->SetTranslate(right, top, 0.0f);
    mBottomLeftPane->SetTranslate(left, bottom, 0.0f);
    mBottomRightPane->SetTranslate(right, bottom, 0.0f);
    mActiveNode->getPosition(&mPosition);
}

void BoxCursorControl::updateActiveNode(DrawTarget target) {
    if (!mActiveNode || !mActiveNode->isMovable(target))
        selectActiveNode_();
}

void BoxCursorControl::setActiveNode_(const BoxCursorNode* node) {
    const auto* prev_node = mActiveNode;
    mActiveNode = node;

    if (prev_node && prev_node != node)
        prev_node->getButton()->InactivateByBoxCursor();

    if (node) {
        node->getPosition(&mPosition);
        node->getScreen()->mLastBoxCursorNode = node;
        if (prev_node != node)
            node->getButton()->ActivateByBoxCursor();
    }
}

void BoxCursorControl::moveNode_(Direction direction) {
    const auto* node = mActiveNode->getRouteNode(direction);
    if (node) {
        if (node == mActiveNode || !node->isMovable(mLayout->getScreen()->getDrawTarget()))
            return;
    } else {
        node = getNodeByDirection_(direction);
        if (!node)
            return;
    }

    node->getScreen()->setButtonOnSoundEnabled(true);
    setActiveNode_(node);
}

void BoxCursorControl::decideNode(bool is_repeat) {
    if (mActiveNode && mActiveNode->isDecidable(mLayout->getScreen()->getDrawTarget(), is_repeat)) {
        auto* button = mActiveNode->getButton();
        button->Down();
        button->SetRepeated(is_repeat);
    }
}

void BoxCursorControl::clearActiveAndReservedActiveNode(const BoxCursorNode* node) {
    if (mActiveNode == node)
        setActiveNode_(nullptr);
    if (mReservedActiveNode == node)
        mReservedActiveNode = nullptr;
}

// NON_MATCHING: loop rotation and branches instead of conditional selects
void BoxCursorControl::selectActiveNode_() {
    auto* screen = mLayout->getScreen();
    const auto* screen_mgr = screen->getScreenMgr();
    const DrawTarget target = screen->getDrawTarget();

    if (mReservedActiveNode) {
        const auto* node = mReservedActiveNode->isMovable(target) ? mReservedActiveNode : nullptr;
        mReservedActiveNode = nullptr;
        if (node) {
            setActiveNode_(node);
            return;
        }
    }

    for (auto& other_screen : *screen_mgr) {
        const DrawTarget screen_target = other_screen.getDrawTarget();
        if (s32(screen_target) != s32(target))
            continue;

        const auto* node = other_screen.mLastBoxCursorNode;
        if (node && node->isMovable(screen_target)) {
            setActiveNode_(node);
            return;
        }

        node = other_screen.mPrimaryBoxCursorNode;
        if (node && node->isMovable(screen_target)) {
            setActiveNode_(node);
            return;
        }
    }

    const BoxCursorNode* nearest_node = nullptr;
    f32 min_distance = std::numeric_limits<f32>::max();
    for (auto& other_screen : *screen_mgr) {
        for (auto& node : other_screen.mBoxCursorNodes) {
            if (!node.isMovable(target))
                continue;

            sead::Vector2f pos;
            node.getPosition(&pos);
            const f32 distance = (mPosition - pos).length();
            if (distance < min_distance) {
                min_distance = distance;
                nearest_node = &node;
            }
        }
    }
    setActiveNode_(nearest_node);
}

Screen* BoxCursorControl::getActiveNodeScreen() {
    return mActiveNode ? mActiveNode->getScreen() : nullptr;
}

bool BoxCursorControl::isEqualActiveNodePartsLayoutName(const sead::SafeString& name) const {
    if (!mActiveNode)
        return false;

    const auto* button = mActiveNode->getButton();
    if (!button)
        return false;

    const auto* layout = button->GetLayout();
    if (!layout)
        return false;

    return IsEqualName(name.cstr(), layout->GetName());
}

// NON_MATCHING: loop rotation and branches instead of conditional selects
const BoxCursorNode* BoxCursorControl::getNodeByDirection_(Direction direction) {
    const DrawTarget target = mLayout->getScreen()->getDrawTarget();
    const auto* screen_mgr = mLayout->getScreen()->getScreenMgr();
    const auto* active_screen = mActiveNode ? mActiveNode->getScreen() : mLayout->getScreen();
    const f32 max_angle = active_screen->mBoxCursorSearchAngle;

    const BoxCursorNode* nearest_node = nullptr;
    f32 min_distance = std::numeric_limits<f32>::max();
    for (auto& screen : *screen_mgr) {
        for (auto& node : screen.mBoxCursorNodes) {
            if (!node.isMovable(target) || mActiveNode == &node)
                continue;

            sead::Vector2f pos;
            node.getPosition(&pos);
            sead::Vector2f dir = pos - mPosition;
            dir.normalize();
            const f32 angle = sead::Mathf::atan2(dir.y, dir.x);
            const f32 angle_diff = NormalizeAngle(GetRadAngleOfDirection(direction) - angle);
            if (sead::Mathf::abs(angle_diff) < max_angle) {
                const f32 distance = (mPosition - pos).length();
                if (distance < min_distance) {
                    min_distance = distance;
                    nearest_node = &node;
                }
            }
        }
    }
    return nearest_node;
}

}  // namespace eui
