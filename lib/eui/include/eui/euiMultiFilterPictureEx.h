#pragma once

#include <nn/ui2d/ui2d_TextureInfo.h>
#include "eui/euiPictureEx.h"

namespace eui {

class FrameBufferMultiFilter;
class LayoutEx;

/// Displays the filtered contents of the frame buffer.
class MultiFilterPictureEx : public PictureEx {
public:
    NN_RUNTIME_TYPEINFO(PictureEx)

    MultiFilterPictureEx(const nn::ui2d::ResPicture* block,
                         const nn::ui2d::ResPicture* override_block,
                         const nn::ui2d::BuildArgSet& arg);
    MultiFilterPictureEx(const MultiFilterPictureEx& other, LayoutEx* layout);
    ~MultiFilterPictureEx() override;

    void DrawSelf(nn::ui2d::DrawInfo& draw_info, nn::gfx::CommandBuffer& command_buffer) override;

private:
    FrameBufferMultiFilter* mFilter;
    nn::ui2d::PlacementTextureInfo mTextureInfo;
};

}  // namespace eui
