#include "eui/euiDrawInfoEx.h"
#include <gfx/seadFrameBuffer.h>
#include <gfx/seadGraphicsContext.h>
#include <gfx/seadViewport.h>
#include "eui/euiDynamicCapturePane.h"

namespace eui {

void DrawInfoEx::freeDynamicTexture() {
    for (auto it = mDynamicCaptures.begin(); it != mDynamicCaptures.end();) {
        auto& pane = *it++;
        pane.freeDynamicTexture();
        mDynamicCaptures.erase(mDynamicCaptures.iterator_to(pane));
    }
}

void DrawInfoEx::applyRenderBufferInfo(const RenderBufferInfo* info) {
    info->frame_buffer->bind(info->draw_context);
    if (info->scissor) {
        info->viewport->applyViewport(info->draw_context, *info->frame_buffer);
        info->scissor->applyScissor(info->draw_context, *info->frame_buffer);
    } else {
        info->viewport->apply(info->draw_context, *info->frame_buffer);
    }
    info->graphics_context->apply(info->draw_context);
}

}  // namespace eui
