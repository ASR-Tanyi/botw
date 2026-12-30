#pragma once

#include <nn/ui2d/ui2d_DrawInfo.h>
#include <nn/util/util_IntrusiveList.h>
#include "eui/euiDynamicCapturePane.h"

namespace agl {
class DrawContext;
class GraphicsContext;
}  // namespace agl

namespace sead {
class DrawContext;
class GraphicsContext;
class FrameBuffer;
class Viewport;
}  // namespace sead

namespace eui {

class DrawInfoEx : public nn::ui2d::DrawInfo {
public:
    NN_RUNTIME_TYPEINFO(nn::ui2d::DrawInfo)

    struct RenderBufferInfo {
        const sead::FrameBuffer* frame_buffer;
        const sead::GraphicsContext* graphics_context;
        const sead::Viewport* viewport;
        /// If this is not null, the viewport is not used as the scissor.
        const sead::Viewport* scissor;
        sead::DrawContext* draw_context;
    };

    using DynamicCaptureList =
        nn::util::IntrusiveList<DynamicCapturePane,
                                nn::util::IntrusiveListMemberNodeTraits<
                                    DynamicCapturePane, &DynamicCapturePane::mCaptureLink>>;

    DrawInfoEx() = default;
    ~DrawInfoEx() override = default;

    /// Frees the textures of the dynamic captures that were made since the last call.
    void freeDynamicTexture();
    static void applyRenderBufferInfo(const RenderBufferInfo* info);

    const RenderBufferInfo* getRenderBufferInfo() const { return mRenderBufferInfo; }
    void setRenderBufferInfo(const RenderBufferInfo* info) { mRenderBufferInfo = info; }
    bool isCapture() const { return mIsCapture; }

    DynamicCaptureList& getDynamicCaptures() { return mDynamicCaptures; }

private:
    /* 0x0f8 */ const RenderBufferInfo* mRenderBufferInfo = nullptr;
    /* 0x100 */ bool mIsCapture = false;
    /* 0x108 */ DynamicCaptureList mDynamicCaptures;
};
static_assert(sizeof(DrawInfoEx) == 0x120);

}  // namespace eui
