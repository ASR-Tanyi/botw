#include "eui/euiMultiFilterPictureEx.h"
#include "eui/euiDrawInfoEx.h"
#include "eui/euiFrameBufferMultiFilter.h"
#include "eui/euiLayoutEx.h"
#include "eui/euiUtil.h"

namespace eui {

MultiFilterPictureEx::MultiFilterPictureEx(const nn::ui2d::ResPicture* block,
                                           const nn::ui2d::ResPicture* override_block,
                                           const nn::ui2d::BuildArgSet& arg)
    : PictureEx(block, override_block, arg), mFilter(nullptr) {
    auto* heap = GetNwAllocatorHeap();
    mFilter = new (heap) FrameBufferMultiFilter;
    mFilter->initialize(heap, *this, static_cast<LayoutEx*>(arg.pLayout));
}

MultiFilterPictureEx::MultiFilterPictureEx(const MultiFilterPictureEx& other, LayoutEx* layout)
    : PictureEx(other) {
    auto* heap = GetNwAllocatorHeap();
    mFilter = new (heap) FrameBufferMultiFilter;
    mFilter->initialize(heap, *this, layout);
}

MultiFilterPictureEx::~MultiFilterPictureEx() {
    if (mFilter) {
        delete mFilter;
        mFilter = nullptr;
    }
}

void MultiFilterPictureEx::DrawSelf(nn::ui2d::DrawInfo& draw_info,
                                    nn::gfx::CommandBuffer& command_buffer) {
    auto& draw_info_ex = static_cast<DrawInfoEx&>(draw_info);
    if (draw_info_ex.isCapture())
        return;

    const auto* texture = mFilter->captureAndFilter(*this, draw_info_ex);
    if (texture) {
        mFilter->applyTextureDataToPictureMaterial(this, &mTextureInfo, texture, draw_info_ex);
        PictureEx::DrawSelf(draw_info, command_buffer);
        mFilter->freeResultTexture(texture);
    } else {
        PictureEx::DrawSelf(draw_info, command_buffer);
    }
}

}  // namespace eui
