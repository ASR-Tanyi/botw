#pragma once

#include "eui/euiPictureEx.h"

namespace eui {

class DynamicCapturePane;

/// Displays the texture of a dynamic capture.
class DynamicCaptureUsePictureEx : public PictureEx {
public:
    NN_RUNTIME_TYPEINFO(PictureEx)

    DynamicCaptureUsePictureEx(const nn::ui2d::ResPicture* block,
                               const nn::ui2d::ResPicture* override_block,
                               const nn::ui2d::BuildArgSet& arg);
    DynamicCaptureUsePictureEx(const DynamicCaptureUsePictureEx& other);
    ~DynamicCaptureUsePictureEx() override = default;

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
