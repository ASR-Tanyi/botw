#pragma once

#include "KingSystem/System/UI/ScreenBaseEx.h"

namespace ksys::ui {

/// Tells the player that the HOME Menu cannot be opened.
class ScreenHomeNixSign : public ScreenBaseEx {
    SEAD_RTTI_OVERRIDE(ScreenHomeNixSign, ScreenBaseEx)
public:
    ScreenHomeNixSign();

protected:
    const char* getLayoutName_() const override { return "HomeNixSign_00"; }
    void onUpdate_() override;
    void onOpenStart_() override;

private:
    /* 0x2fc */ f32 mTime = 0.0;
};
static_assert(sizeof(ScreenHomeNixSign) == 0x300);

}  // namespace ksys::ui
