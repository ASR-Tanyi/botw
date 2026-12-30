#include "eui/euiButtonGroup.h"
#include "eui/euiLayoutEx.h"
#include "eui/euiScreen.h"
#include "eui/euiUtil.h"

namespace eui {

namespace {

/// Checks at most once whether a button that excludes other buttons is being pressed.
class ExcludingDownChecker {
public:
    explicit ExcludingDownChecker(const ButtonGroup* group) : mGroup(group) {}

    bool IsExcluded() {
        if (mState == State::Unknown)
            mState = mGroup->IsExistExcludingDown() ? State::Excluded : State::NotExcluded;
        return mState == State::Excluded;
    }

private:
    enum class State {
        Unknown,
        Excluded,
        NotExcluded,
    };

    const ButtonGroup* mGroup;
    State mState = State::Unknown;
};

/// @return the layout that contains the parts pane if this is the button of a parts layout.
const LayoutEx* GetParentLayout(const AnimButton& button) {
    if (button.GetFlags().isOn(ButtonBase::Flag_IsPartsButton))
        return button.GetLayout()->getParentLayout();
    return button.GetLayout();
}

}  // namespace

ButtonGroup::ButtonGroup() = default;

ButtonGroup::~ButtonGroup() = default;

// NON_MATCHING: reordering of the block that ends the hit test
void ButtonGroup::Update(const sead::Vector2f* pos, bool is_down, bool is_release, bool is_repeat) {
    AnimButton* hit_button = nullptr;
    ExcludingDownChecker checker{this};
    bool is_dragging = false;

    if (mDragButton) {
        mDragButton->UpdateDrag(pos);
        if (pos && mFlags.isOn(Flag_HitTestEnabled) && mDragButton->IsActive() &&
            !checker.IsExcluded()) {
            hit_button = mDragButton;
        }

        if (hit_button && !is_release) {
            is_dragging = true;
        } else {
            mDragButton->FinishDrag(pos);
            if (mDragButton->IsTouch())
                mHitButton = nullptr;
            mDragButton = nullptr;
        }
    }

    if (!is_dragging) {
        if (pos && mFlags.isOn(Flag_HitTestEnabled)) {
            // The buttons that were added last are drawn on top of the other ones.
            for (auto it = mButtons.rbegin(), end = mButtons.rend(); it != end; ++it) {
                if (it->IsActive() && it->HitTest(*pos)) {
                    if (!checker.IsExcluded())
                        hit_button = &*it;
                    break;
                }
            }
        }

        if (!mFlags.isOn(Flag_TouchDevice)) {
            if (mHitButton != hit_button) {
                if (mHitButton)
                    mHitButton->Off();
                if (hit_button) {
                    hit_button->GetLayout()->getScreen()->setButtonOnSoundEnabled(true);
                    hit_button->On();
                }
                mHitButton = hit_button;
            }

            if (hit_button &&
                (is_down ||
                 (is_repeat && hit_button->GetFlags().isOn(ButtonBase::Flag_RepeatOn))) &&
                !checker.IsExcluded()) {
                mHitButton->Down();
                mHitButton->SetRepeated(is_repeat);
            }
        } else if (mHitButton != hit_button) {
            if (mHitButton && !mHitButton->GetFlags().isOn(ButtonBase::Flag_DownWithTouchOn)) {
                if (is_release && !checker.IsExcluded())
                    mHitButton->Down();
                else
                    mHitButton->Off();
            }

            if (hit_button) {
                if ((is_down && !checker.IsExcluded()) ||
                    hit_button->GetFlags().isOn(ButtonBase::Flag_NoTrigTouchOn)) {
                    hit_button->GetLayout()->getScreen()->setButtonOnSoundEnabled(true);
                    if (hit_button->GetFlags().isOn(ButtonBase::Flag_DownWithTouchOn))
                        hit_button->Down();
                    else
                        hit_button->On();
                } else {
                    hit_button = nullptr;
                }
            }
            mHitButton = hit_button;
        } else if (hit_button && is_repeat &&
                   hit_button->GetFlags().isOn(ButtonBase::Flag_RepeatOn) &&
                   !checker.IsExcluded()) {
            mHitButton->Down();
            mHitButton->SetRepeated(true);
            if (!mHitButton->GetFlags().isOn(ButtonBase::Flag_DownWithTouchOn))
                hit_button->On();
        }

        if (mHitButton && mHitButton->GetFlags().isOn(ButtonBase::Flag_Draggable)) {
            if (mHitButton->IsTouch() || (is_down && !checker.IsExcluded())) {
                if (!mDragButton && !is_release) {
                    mDragButton = mHitButton;
                    mDragButton->StartDrag(*pos);
                }
            }
        }
    }

    for (auto it = mUpdateList.begin(); it != mUpdateList.end();) {
        const auto current = it++;
        current->Update(1.0f);
        if (current->GetState() == ButtonBase::State_OffIdle && !current->HasAction())
            mUpdateList.erase(current);
    }
}

void ButtonGroup::SetTouchDevice(bool touch) {
    mFlags.change(Flag_TouchDevice, touch);
    for (auto& button : mButtons)
        button.SetTouch(touch);
}

AnimButton* ButtonGroup::FindDownButton() {
    for (auto& button : mButtons) {
        if (button.IsDowning())
            return &button;
    }
    return nullptr;
}

AnimButton* ButtonGroup::FindButtonByName(const char* name) {
    for (auto& button : mButtons) {
        if (IsEqualName(name, button.GetName()))
            return &button;
    }
    return nullptr;
}

AnimButton* ButtonGroup::FindButtonByNameWithParentParts(const char* name, const char* parts_name) {
    for (auto& button : mButtons) {
        const auto* layout = GetParentLayout(button);
        if (IsEqualName(name, button.GetName()) && layout &&
            IsEqualName(parts_name, layout->GetRootPane()->GetName())) {
            return &button;
        }
    }
    return nullptr;
}

AnimButton* ButtonGroup::FindButtonByNameWithParentLayout(const char* name,
                                                          const LayoutEx* layout) {
    for (auto& button : mButtons) {
        const auto* parent_layout = GetParentLayout(button);
        if (IsEqualName(name, button.GetName()) && parent_layout == layout)
            return &button;
    }
    return nullptr;
}

AnimButton* ButtonGroup::FindButtonByTag(s32 tag) {
    for (auto& button : mButtons) {
        if (button.GetTag() == tag)
            return &button;
    }
    return nullptr;
}

bool ButtonGroup::IsExistExcludingDown() const {
    if (!mFlags.isOn(Flag_ExcludeDown))
        return false;

    for (const auto& button : mButtons) {
        if (button.GetFlags().isOn(ButtonBase::Flag_ExcludesDown) && button.IsDowning())
            return true;
    }
    return false;
}

void ButtonGroup::ForceOffAll() {
    for (auto& button : mButtons)
        button.ForceOff();
}

}  // namespace eui
