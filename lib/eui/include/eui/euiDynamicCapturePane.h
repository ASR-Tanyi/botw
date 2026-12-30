#pragma once

#include <common/aglRenderBuffer.h>
#include <common/aglRenderTarget.h>
#include <gfx/seadColor.h>
#include <nn/ui2d/ui2d_Pane.h>
#include <nn/ui2d/ui2d_TextureInfo.h>
#include <nn/util/util_IntrusiveList.h>
#include <prim/seadBitFlag.h>

namespace agl::utl {
class MultiFilter;
}

namespace sead {
class Heap;
}

namespace eui {

class LayoutEx;

/// A capture pane whose texture only exists while the layout is drawn.
class DynamicCapturePane : public nn::ui2d::Pane {
public:
    NN_RUNTIME_TYPEINFO(nn::ui2d::Pane)

    DynamicCapturePane(const nn::ui2d::ResPane* block, const nn::ui2d::BuildArgSet& arg);
    DynamicCapturePane(const DynamicCapturePane& other, LayoutEx* layout);
    ~DynamicCapturePane() override;

    void Calculate(nn::ui2d::DrawInfo& draw_info, CalculateContext& context,
                   bool force_dirty) override;
    void Draw(nn::ui2d::DrawInfo& draw_info, nn::gfx::CommandBuffer& command_buffer) override;

    void freeDynamicTexture();
    void applyTextureInfoToMaterialForCalculate(nn::ui2d::Pane* pane,
                                                const nn::ui2d::Size& layout_size, s32 tex_map_idx);

    const agl::TextureData* getDynamicTexture() const { return mDynamicTexture; }
    const nn::ui2d::TextureInfo& getTextureInfo() const { return mTextureInfo; }

    /* 0x0e0 */ nn::util::IntrusiveListNode mCaptureLink;

private:
    void initialize_(LayoutEx* layout);

    /* 0x0f0 */ sead::BitFlag8 mFlags = 0;
    /* 0x0f8 */ sead::Color4f* mClearColor = nullptr;
    /* 0x100 */ agl::utl::MultiFilter* mMultiFilter = nullptr;
    /* 0x108 */ nn::ui2d::PlacementTextureInfo mTextureInfo;
    /* 0x120 */ const agl::TextureData* mDynamicTexture = nullptr;
    /* 0x128 */ agl::RenderBuffer mRenderBuffer;
    /* 0x190 */ agl::RenderTargetColor mRenderTarget;
};
static_assert(sizeof(DynamicCapturePane) == 0x310);

}  // namespace eui
