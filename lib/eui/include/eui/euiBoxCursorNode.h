#pragma once

#include <container/seadListImpl.h>
#include <container/seadSafeArray.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "eui/euiDirection.h"
#include "eui/euiDrawTarget.h"

namespace eui {

class AnimButton;
class Screen;

/// A button that can be selected by a box cursor.
class BoxCursorNode {
    SEAD_RTTI_BASE(BoxCursorNode)
public:
    BoxCursorNode();
    virtual ~BoxCursorNode();

    virtual void initialize(AnimButton* button, Screen* screen);
    virtual bool isMovable(DrawTarget target) const;
    virtual bool isDecidable(DrawTarget target, bool is_repeat) const;

    void eraseNodeFromRouteNodes(const BoxCursorNode* node);
    void getPosition(sead::Vector2f* pos) const;

    AnimButton* getButton() const { return mButton; }
    Screen* getScreen() const { return mScreen; }
    const BoxCursorNode* getRouteNode(Direction direction) const { return mRouteNodes[direction]; }
    static constexpr size_t getListNodeOffset() { return offsetof(BoxCursorNode, mListNode); }

private:
    friend class Screen;

    /* 0x08 */ sead::ListNode mListNode;
    /* 0x18 */ AnimButton* mButton = nullptr;
    /* 0x20 */ Screen* mScreen = nullptr;
    /// The next node for each Direction. Optional.
    /* 0x28 */ sead::SafeArray<const BoxCursorNode*, 4> mRouteNodes{};
};
static_assert(sizeof(BoxCursorNode) == 0x48);

}  // namespace eui
