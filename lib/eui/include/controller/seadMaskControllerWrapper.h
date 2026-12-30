#pragma once

// TODO: move this to sead.

#include <controller/seadControllerWrapperBase.h>

namespace sead {

/// A controller wrapper whose buttons can consist of several buttons of the controller.
class MaskControllerWrapper : public ControllerWrapperBase {
    SEAD_RTTI_OVERRIDE(MaskControllerWrapper, ControllerWrapperBase)
public:
    MaskControllerWrapper();
    ~MaskControllerWrapper() override = default;

    void calc(u32 prev_hold, bool prev_pointer_on) override;
    void setPadConfig(s32 padbit_max, const u32* pad_config, bool enable_stickcross_emulation);

private:
    u32 mPadMasks[cPadIdx_MaxBase];
};
static_assert(sizeof(MaskControllerWrapper) == 0x218);

}  // namespace sead
