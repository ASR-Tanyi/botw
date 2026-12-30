#include "eui/euiDynamicCaptureUsePictureEx.h"
#include <nn/ui2d/ui2d_Layout.h>
#include "eui/euiDynamicCapturePane.h"
#include "eui/euiUtil.h"

namespace eui {

DynamicCaptureUsePictureEx::DynamicCaptureUsePictureEx(const nn::ui2d::ResPicture* block,
                                                       const nn::ui2d::ResPicture* override_block,
                                                       const nn::ui2d::BuildArgSet& arg)
    : PictureEx(block, override_block, arg) {}

DynamicCaptureUsePictureEx::DynamicCaptureUsePictureEx(const DynamicCaptureUsePictureEx& other)
    : PictureEx(other), mCapturePane(other.mCapturePane), mTexMapIdx(other.mTexMapIdx) {}

void DynamicCaptureUsePictureEx::setupDynamicCapture(DynamicCapturePane* pane, u8 tex_map_idx) {
    mCapturePane = pane;
    mTexMapIdx = tex_map_idx;
}

void DynamicCaptureUsePictureEx::Calculate(nn::ui2d::DrawInfo& draw_info, CalculateContext& context,
                                           bool force_dirty) {
    if (mCapturePane) {
        mCapturePane->applyTextureInfoToMaterialForCalculate(this, context.pLayout->GetLayoutSize(),
                                                             mTexMapIdx);
    }
    PictureEx::Calculate(draw_info, context, force_dirty);
}

void DynamicCaptureUsePictureEx::DrawSelf(nn::ui2d::DrawInfo& draw_info,
                                          nn::gfx::CommandBuffer& command_buffer) {
    if (!mCapturePane || !mCapturePane->getDynamicTexture())
        return;

    ApplyTextureInfoToMaterial(this, mCapturePane->getTextureInfo(), mTexMapIdx);
    PictureEx::DrawSelf(draw_info, command_buffer);
}

}  // namespace eui
