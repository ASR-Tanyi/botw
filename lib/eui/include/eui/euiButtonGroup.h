#pragma once

#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include "eui/euiAnimButton.h"

namespace eui {

/// The buttons of a screen.
class ButtonGroup {
public:
    using ButtonList = nn::util::IntrusiveList<
        AnimButton,
        nn::util::IntrusiveListMemberNodeTraits<ControlBase, &ControlBase::m_Link, AnimButton>>;
    using UpdateList = nn::util::IntrusiveList<
        ButtonBase, nn::util::IntrusiveListMemberNodeTraits<ButtonBase, &ButtonBase::mUpdateLink>>;

    enum Flag {
        /// Buttons that have ButtonBase::Flag_ExcludesDown exclude each other.
        Flag_ExcludeDown = 1 << 0,
        Flag_HitTestEnabled = 1 << 1,
        Flag_TouchDevice = 1 << 2,
    };

    ButtonGroup();
    virtual ~ButtonGroup();

    /// @param pos  The position of the pointer. Null if there is none.
    virtual void Update(const sead::Vector2f* pos, bool is_down, bool is_release, bool is_repeat);
    void SetTouchDevice(bool touch);

    AnimButton* FindDownButton();
    AnimButton* FindButtonByName(const char* name);
    AnimButton* FindButtonByNameWithParentParts(const char* name, const char* parts_name);
    AnimButton* FindButtonByNameWithParentLayout(const char* name, const LayoutEx* layout);
    AnimButton* FindButtonByTag(s32 tag);
    /// @return whether a button that excludes other buttons is being pressed.
    bool IsExistExcludingDown() const;
    void ForceOffAll();

    void SetHitTestEnabled(bool on) { mFlags.change(Flag_HitTestEnabled, on); }
    bool IsHitTestEnabled() const { return mFlags.isOn(Flag_HitTestEnabled); }
    ButtonList& GetButtonList() { return mButtons; }
    UpdateList& GetUpdateList() { return mUpdateList; }
    AnimButton* GetHitButton() const { return mHitButton; }

private:
    /* 0x08 */ ButtonList mButtons;
    /* 0x18 */ UpdateList mUpdateList;
    /* 0x28 */ AnimButton* mHitButton = nullptr;
    /* 0x30 */ AnimButton* mDragButton = nullptr;
    /* 0x38 */ sead::BitFlag32 mFlags = Flag_ExcludeDown | Flag_HitTestEnabled;
};
static_assert(sizeof(ButtonGroup) == 0x40);

}  // namespace eui
