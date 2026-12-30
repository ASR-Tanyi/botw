#pragma once

#include <basis/seadTypes.h>
#include <nn/font/font_Util.h>
#include <nn/util/util_IntrusiveList.h>
#include "eui/euiListUtil.h"

namespace eui {

class LayoutEx;

/// Something that is attached to panes and that is updated every frame (buttons, cursors...)
class ControlBase {
public:
    virtual const char* getClassName() const;
    NN_RUNTIME_TYPEINFO_BASE()

    ControlBase();
    virtual ~ControlBase();

    virtual void Update(f32 step);

    const char* GetName() const { return mName; }
    LayoutEx* GetLayout() const { return mLayout; }

    /* 0x08 */ nn::util::IntrusiveListNode m_Link;

protected:
    /* 0x18 */ const char* mName = nullptr;
    /* 0x20 */ LayoutEx* mLayout = nullptr;
};
static_assert(sizeof(ControlBase) == 0x28);

using ControlList = nn::util::IntrusiveList<
    ControlBase,
    nn::util::IntrusiveListMemberNodeTraits<ControlBase, &ControlBase::m_Link, ControlBase>>;

}  // namespace eui
