#include "eui/euiDynamicCaptureUseWindowEx.h"
#include <nn/ui2d/ui2d_Layout.h>
#include "eui/euiDynamicCapturePane.h"
#include "eui/euiUtil.h"

namespace eui {

DynamicCaptureUseWindowEx::DynamicCaptureUseWindowEx(const nn::ui2d::ResWindow* block,
                                                     const nn::ui2d::ResWindow* override_block,
                                                     const nn::ui2d::BuildArgSet& arg)
    : WindowEx(block, override_block, arg) {}

DynamicCaptureUseWindowEx::DynamicCaptureUseWindowEx(const DynamicCaptureUseWindowEx& other)
    : WindowEx(other), mCapturePane(other.mCapturePane), mTexMapIdx(other.mTexMapIdx) {}

void DynamicCaptureUseWindowEx::setupDynamicCapture(DynamicCapturePane* pane, u8 tex_map_idx) {
    mCapturePane = pane;
    mTexMapIdx = tex_map_idx;
}

void DynamicCaptureUseWindowEx::Calculate(nn::ui2d::DrawInfo& draw_info, CalculateContext& context,
                                          bool force_dirty) {
    if (mCapturePane) {
        mCapturePane->applyTextureInfoToMaterialForCalculate(this, context.pLayout->GetLayoutSize(),
                                                             mTexMapIdx);
    }
    WindowEx::Calculate(draw_info, context, force_dirty);
}

void DynamicCaptureUseWindowEx::DrawSelf(nn::ui2d::DrawInfo& draw_info,
                                         nn::gfx::CommandBuffer& command_buffer) {
    if (!mCapturePane || !mCapturePane->getDynamicTexture())
        return;

    ApplyTextureInfoToMaterial(this, mCapturePane->getTextureInfo(), mTexMapIdx);
    WindowEx::DrawSelf(draw_info, command_buffer);
}

}  // namespace eui
