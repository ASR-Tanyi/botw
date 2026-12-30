#pragma once

#include "KingSystem/System/UI/ScreenBaseEx.h"

namespace ksys::ui {

/// The icon that is shown while data is being loaded or saved.
class ScreenLoadSaveIcon : public ScreenBaseEx {
    SEAD_RTTI_OVERRIDE(ScreenLoadSaveIcon, ScreenBaseEx)
public:
    ScreenLoadSaveIcon();

    void setSaving(bool saving);
    void setLoading(bool loading);
    bool isHidden() const { return mIsHidden; }

protected:
    const char* getLayoutName_() const override { return "LoadSaveIcon_00"; }
    void onInitialize_(sead::Heap* heap) override;
    void onUpdate_() override;
    void onCloseEnd_() override;

private:
    /* 0x300 */ eui::LayoutEx* mIconLayout = nullptr;
    /* 0x308 */ eui::Animator* mTypeAnimator = nullptr;
    /* 0x310 */ eui::Animator* mColorAnimator = nullptr;
    /* 0x318 */ bool mIsSaving = false;
    /* 0x319 */ bool mIsLoading = false;
    /* 0x31a */ bool mIsHidden = true;
    /// The save icon is shown for at least that amount of time.
    /* 0x31c */ f32 mSaveTimer = 0.0;
    /// The load icon is not shown if loading takes less time than that.
    /* 0x320 */ f32 mShowDelay = 0.0;
    /* 0x324 */ f32 mLoadDelay = 0.0;
};
static_assert(sizeof(ScreenLoadSaveIcon) == 0x328);

}  // namespace ksys::ui
