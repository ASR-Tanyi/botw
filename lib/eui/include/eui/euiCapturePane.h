#pragma once

#include <common/aglRenderBuffer.h>
#include <common/aglRenderTarget.h>
#include <gfx/seadColor.h>
#include <nn/ui2d/ui2d_Pane.h>
#include <nn/ui2d/ui2d_TextureInfo.h>
#include <prim/seadBitFlag.h>

namespace agl::utl {
class MultiFilter;
}

namespace sead {
class Heap;
}

namespace eui {

class LayoutEx;

/// Draws its children to a texture, which can be used by other panes.
class CapturePane : public nn::ui2d::Pane {
public:
    NN_RUNTIME_TYPEINFO(nn::ui2d::Pane)

    enum Flag : u8 {
        Flag_IsCaptured = 1 << 0,
        Flag_NoClear = 1 << 1,
        Flag_WorkFormat = 1 << 2,
        Flag_OutputAlpha255 = 1 << 3,
        Flag_OriginalSize = 1 << 4,
    };

    CapturePane(const nn::ui2d::ResPane* block, const nn::ui2d::BuildArgSet& arg);
    CapturePane(const CapturePane& other, LayoutEx* layout);
    ~CapturePane() override;

    void Calculate(nn::ui2d::DrawInfo& draw_info, CalculateContext& context,
                   bool force_dirty) override;
    void Draw(nn::ui2d::DrawInfo& draw_info, nn::gfx::CommandBuffer& command_buffer) override;

    static sead::Color4f* setupClearColor_(sead::Heap* heap, nn::ui2d::Pane* pane, LayoutEx* layout,
                                           sead::BitFlag8* flags);
    static void setupCaptureOutputAlpha255_(nn::ui2d::Pane* pane, sead::BitFlag8* flags);
    static void setupCaptureOriginalSize_(nn::ui2d::Pane* pane, sead::BitFlag8* flags);
    static const agl::TextureData*
    drawCapture_(nn::ui2d::Pane* pane, nn::ui2d::DrawInfo& draw_info, sead::BitFlag8* flags,
                 agl::utl::MultiFilter* filter, agl::RenderBuffer* render_buffer,
                 agl::RenderTargetColor* render_target, sead::Color4f* clear_color,
                 nn::gfx::CommandBuffer& command_buffer);

    void initializeCaptureTextureData_(sead::Heap* heap, const char* name);
    void freeDynamicTexture();

    void requestCapture() { mIsCaptureRequested = true; }
    nn::ui2d::TextureInfo* getTextureInfo() { return &mTextureInfo; }

private:
    void initialize_(LayoutEx* layout);

    /* 0x0da */ sead::BitFlag8 mFlags = 0;
    /* 0x0db */ bool mIsCaptureRequested = true;
    /* 0x0dc */ bool mIsCaptureAlways = false;
    /* 0x0dd */ bool _dd = false;
    /* 0x0e0 */ sead::Color4f* mClearColor = nullptr;
    /* 0x0e8 */ agl::utl::MultiFilter* mMultiFilter = nullptr;
    /* 0x0f0 */ nn::ui2d::TextureInfo mTextureInfo;
    /* 0x108 */ const agl::TextureData* mDynamicTexture = nullptr;
    /* 0x110 */ agl::RenderBuffer mRenderBuffer;
    /* 0x178 */ agl::RenderTargetColor mRenderTarget;
};
static_assert(sizeof(CapturePane) == 0x2f0);

}  // namespace eui
