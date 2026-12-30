#pragma once

#include "KingSystem/System/UI/ScreenBaseEx.h"

namespace ksys::ui {

/// The box cursor.
class ScreenBoxCursorTV : public ScreenBaseEx {
    SEAD_RTTI_OVERRIDE(ScreenBoxCursorTV, ScreenBaseEx)
public:
    ScreenBoxCursorTV();
    ~ScreenBoxCursorTV() override;

protected:
    const char* getLayoutName_() const override;
    void onInitialize_(sead::Heap* heap) override;
    void onOpenStart_() override;

private:
    /* 0x300 */ eui::Animator* mTypeAnimator = nullptr;
};
static_assert(sizeof(ScreenBoxCursorTV) == 0x308);

}  // namespace ksys::ui
