#pragma once

#include "eui/euiAnimButton.h"

namespace eui {

/// A button that stays pressed until it is cancelled.
class SelectButton : public AnimButton {
public:
    const char* getClassName() const override;
    NN_RUNTIME_TYPEINFO(AnimButton)

    SelectButton() = default;
    SelectButton(const SelectButton& other, LayoutEx* layout, sead::Heap* heap);
    ~SelectButton() override = default;

    bool HitTest(const sead::Vector2f& pos) const override;

protected:
    bool ProcessOn() override;
    bool ProcessOff() override;
    bool ProcessCancel() override;
    bool UpdateCancel() override;
    void StartCancel() override;
    void FinishDown() override;
    void FinishCancel() override;
    void BuildStateAnim(const nn::ui2d::ControlSrc& src, LayoutEx* layout) override;
};

}  // namespace eui
