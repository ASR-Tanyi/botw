#pragma once

#include <nn/ui2d/ui2d_TextureInfo.h>
#include "eui/euiWindowEx.h"

namespace eui {

class FrameBufferMultiFilter;
class LayoutEx;

/// Displays the filtered contents of the frame buffer.
class MultiFilterWindowEx : public WindowEx {
public:
    NN_RUNTIME_TYPEINFO(WindowEx)

    MultiFilterWindowEx(const nn::ui2d::ResWindow* block, const nn::ui2d::ResWindow* override_block,
                        const nn::ui2d::BuildArgSet& arg);
    MultiFilterWindowEx(const MultiFilterWindowEx& other, LayoutEx* layout);
    ~MultiFilterWindowEx() override;

    void DrawSelf(nn::ui2d::DrawInfo& draw_info, nn::gfx::CommandBuffer& command_buffer) override;

private:
    FrameBufferMultiFilter* mFilter = nullptr;
    nn::ui2d::PlacementTextureInfo mTextureInfo;
};

}  // namespace eui
