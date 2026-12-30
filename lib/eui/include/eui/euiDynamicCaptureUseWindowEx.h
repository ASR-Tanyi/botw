#pragma once

#include "eui/euiWindowEx.h"

namespace eui {

class DynamicCapturePane;

/// Displays the texture of a dynamic capture.
class DynamicCaptureUseWindowEx : public WindowEx {
public:
    NN_RUNTIME_TYPEINFO(WindowEx)

    DynamicCaptureUseWindowEx(const nn::ui2d::ResWindow* block,
                              const nn::ui2d::ResWindow* override_block,
                              const nn::ui2d::BuildArgSet& arg);
    DynamicCaptureUseWindowEx(const DynamicCaptureUseWindowEx& other);
    ~DynamicCaptureUseWindowEx() override = default;

    /// @param tex_map_idx  The texture of the materials that is replaced.
    void setupDynamicCapture(DynamicCapturePane* pane, u8 tex_map_idx);

    void Calculate(nn::ui2d::DrawInfo& draw_info, CalculateContext& context,
                   bool force_dirty) override;
    void DrawSelf(nn::ui2d::DrawInfo& draw_info, nn::gfx::CommandBuffer& command_buffer) override;

private:
    DynamicCapturePane* mCapturePane = nullptr;
    u8 mTexMapIdx = 0;
};

}  // namespace eui
