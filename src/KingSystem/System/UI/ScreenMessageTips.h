#pragma once

#include "KingSystem/System/UI/ScreenBaseEx.h"
#include "KingSystem/System/UI/TipsContents.h"

namespace ksys::ui {

/// Shows how to perform an action.
class ScreenMessageTips : public ScreenBaseEx {
    SEAD_RTTI_OVERRIDE(ScreenMessageTips, ScreenBaseEx)
public:
    ScreenMessageTips();
    ~ScreenMessageTips() override;

    bool isEnableControl() const override { return true; }

    /// Does nothing.
    void sub_71010A8B08(const sead::SafeString& file, const sead::SafeString& label);
    /// @return whether there is a message for the tip.
    bool setTip(TipType type, const eui::MessageSet* messages, const sead::SafeString& label);
    /// @return whether the screen is going to be closed.
    bool requestClose(TipType type);

protected:
    const char* getLayoutName_() const override;
    void doDraw_(const eui::DrawInfoEx::RenderBufferInfo* info) override;
    void onInitialize_(sead::Heap* heap) override;
    void onUpdate_() override;
    void onOpenStart_() override;
    void onCloseStart_() override;

private:
    /* 0x300 */ eui::LayoutEx* mButtonLayout = nullptr;
    /* 0x308 */ eui::Animator* mButtonDecideAnimator = nullptr;
    /* 0x310 */ bool mIsButtonShown = false;
    /* 0x318 */ TipsContents mContents;
    /* 0x3a8 */ TipType mType = TipType::Num;
    /* 0x3ac */ TipType mCloseRequestType = TipType::Num;
    /// The tip disappears if one of these buttons is held.
    /* 0x3b0 */ u32 mCloseButtonMask = 3;
    /* 0x3b4 */ u32 _3b4 = 0;
};
static_assert(sizeof(ScreenMessageTips) == 0x3b8);

}  // namespace ksys::ui
