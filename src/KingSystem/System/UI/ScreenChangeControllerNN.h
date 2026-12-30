#pragma once

#include "KingSystem/System/UI/ScreenBaseEx.h"

namespace ksys::ui {

/// Asks the player to change the controller. The screen is closed immediately.
class ScreenChangeControllerNN : public ScreenBaseEx {
    SEAD_RTTI_OVERRIDE(ScreenChangeControllerNN, ScreenBaseEx)
public:
    ScreenChangeControllerNN();

protected:
    const char* getLayoutName_() const override { return "ChangeControllerNN_00"; }
    void onUpdate_() override;
};
static_assert(sizeof(ScreenChangeControllerNN) == 0x300);

}  // namespace ksys::ui
