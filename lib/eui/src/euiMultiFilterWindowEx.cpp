#include "eui/euiMultiFilterWindowEx.h"
#include "eui/euiDrawInfoEx.h"
#include "eui/euiFrameBufferMultiFilter.h"
#include "eui/euiLayoutEx.h"
#include "eui/euiUtil.h"

namespace eui {

MultiFilterWindowEx::MultiFilterWindowEx(const nn::ui2d::ResWindow* block,
                                         const nn::ui2d::ResWindow* override_block,
                                         const nn::ui2d::BuildArgSet& arg)
    : WindowEx(block, override_block, arg) {
    auto* heap = GetNwAllocatorHeap();
    mFilter = new (heap) FrameBufferMultiFilter;
    mFilter->initialize(heap, *this, static_cast<LayoutEx*>(arg.pLayout));
}

MultiFilterWindowEx::MultiFilterWindowEx(const MultiFilterWindowEx& other, LayoutEx* layout)
    : WindowEx(other) {
    auto* heap = GetNwAllocatorHeap();
    mFilter = new (heap) FrameBufferMultiFilter;
    mFilter->initialize(heap, *this, layout);
}

MultiFilterWindowEx::~MultiFilterWindowEx() {
    if (mFilter) {
        delete mFilter;
        mFilter = nullptr;
    }
}

void MultiFilterWindowEx::DrawSelf(nn::ui2d::DrawInfo& draw_info,
                                   nn::gfx::CommandBuffer& command_buffer) {
    auto& draw_info_ex = static_cast<DrawInfoEx&>(draw_info);
    if (draw_info_ex.isCapture())
        return;

    const auto* texture = mFilter->captureAndFilter(*this, draw_info_ex);
    if (texture) {
        mFilter->applyTextureDataToWindowMaterial(this, &mTextureInfo, texture, draw_info_ex);
        WindowEx::DrawSelf(draw_info, command_buffer);
        mFilter->freeResultTexture(texture);
    } else {
        WindowEx::DrawSelf(draw_info, command_buffer);
    }
}

}  // namespace eui
