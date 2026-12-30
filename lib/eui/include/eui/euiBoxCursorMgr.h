#pragma once

#include <container/seadSafeArray.h>
#include <prim/seadBitFlag.h>
#include <prim/seadEnum.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "eui/euiDrawTarget.h"

namespace sead {
class ControllerBase;
}

namespace eui {

class BoxCursorControl;
class BoxCursorNode;
class Screen;
class ScreenMgr;

/// Manages the box cursor of each draw target.
class BoxCursorMgr {
    SEAD_RTTI_BASE(BoxCursorMgr)
public:
    SEAD_ENUM(Action, None, Decide, DecideRepeat, MoveUp, MoveDown, MoveLeft, MoveRight)

    BoxCursorMgr();
    virtual ~BoxCursorMgr();

    virtual void setAction(Action action);
    virtual void moveBoxCursor(const BoxCursorNode* node);
    virtual void updateDrawTarget(DrawTarget target);
    virtual void update();

    Screen* getActiveNodeScreen(DrawTarget target);
    bool isEqualActiveNodePartsLayoutName(DrawTarget target, const sead::SafeString& name) const;
    void setEnable(DrawTarget target, bool enable);
    void setActionWithController(const sead::ControllerBase* controller);
    void eraseNodeLinks(const BoxCursorNode* node);
    void registerControl(DrawTarget target, BoxCursorControl* control);

    Action getAction() const { return mAction; }
    bool isEnabled(DrawTarget target) const { return mEnabledTargets.isOnBit(target); }

private:
    friend class ScreenMgr;

    /* 0x08 */ ScreenMgr* mScreenMgr = nullptr;
    /* 0x10 */ Action mAction = Action::None;
    /* 0x14 */ sead::BitFlag8 mEnabledTargets = 0;
    /* 0x18 */ sead::SafeArray<BoxCursorControl*, 2> mControls{};
};
static_assert(sizeof(BoxCursorMgr) == 0x28);

}  // namespace eui
