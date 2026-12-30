#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "eui/euiControlBase.h"
#include "eui/euiDirection.h"
#include "eui/euiDrawTarget.h"

namespace nn::ui2d {
class ControlSrc;
class Pane;
}  // namespace nn::ui2d

namespace eui {

class BoxCursorNode;
class Screen;

/// A box that surrounds the button that is being selected.
class BoxCursorControl : public ControlBase {
public:
    const char* getClassName() const override;
    NN_RUNTIME_TYPEINFO(ControlBase)

    BoxCursorControl();
    ~BoxCursorControl() override;

    void initialize(const nn::ui2d::ControlSrc& src, LayoutEx* layout);
    void Update(f32 step) override;

    void updateActiveNode(DrawTarget target);
    /// Presses the button that is being selected.
    void decideNode(bool is_repeat);
    void clearActiveAndReservedActiveNode(const BoxCursorNode* node);
    Screen* getActiveNodeScreen();
    bool isEqualActiveNodePartsLayoutName(const sead::SafeString& name) const;

    const BoxCursorNode* getActiveNode() const { return mActiveNode; }
    /// The node will be selected during the next update.
    void reserveActiveNode(const BoxCursorNode* node) { mReservedActiveNode = node; }

private:
    friend class BoxCursorMgr;

    void setActiveNode_(const BoxCursorNode* node);
    void moveNode_(Direction direction);
    /// Selects the last node that was selected or the nearest node.
    void selectActiveNode_();
    const BoxCursorNode* getNodeByDirection_(Direction direction);

    /* 0x28 */ nn::ui2d::Pane* mTopLeftPane = nullptr;
    /* 0x30 */ nn::ui2d::Pane* mTopRightPane = nullptr;
    /* 0x38 */ nn::ui2d::Pane* mBottomLeftPane = nullptr;
    /* 0x40 */ nn::ui2d::Pane* mBottomRightPane = nullptr;
    /* 0x48 */ const BoxCursorNode* mActiveNode = nullptr;
    /* 0x50 */ const BoxCursorNode* mReservedActiveNode = nullptr;
    /* 0x58 */ sead::Vector2f mPosition = sead::Vector2f::zero;
};
static_assert(sizeof(BoxCursorControl) == 0x60);

}  // namespace eui
