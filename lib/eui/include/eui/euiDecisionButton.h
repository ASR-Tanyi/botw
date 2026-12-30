#pragma once

#include "eui/euiAnimButton.h"

namespace eui {

/// A button that stays pressed.
class DecisionButton : public AnimButton {
public:
    const char* getClassName() const override;
    NN_RUNTIME_TYPEINFO(AnimButton)

    DecisionButton() { mFlags.set(Flag_ExcludesDown); }
    DecisionButton(const DecisionButton& other, LayoutEx* layout, sead::Heap* heap);
    ~DecisionButton() override = default;

protected:
    bool ProcessOn() override;
    bool ProcessOff() override;
    void FinishDown() override;
};

}  // namespace eui
