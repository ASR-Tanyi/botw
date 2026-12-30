#pragma once

#include <common/aglTextureData.h>
#include <container/seadBuffer.h>
#include <math/seadVector.h>
#include "eui/euiPictureEx.h"

namespace sead {
class Heap;
}

namespace eui {

/// Draws a texture several times.
class MassDrawPane : public PictureEx {
public:
    NN_RUNTIME_TYPEINFO(PictureEx)

    MassDrawPane(const nn::ui2d::ResPicture* block, const nn::ui2d::ResPicture* override_block,
                 const nn::ui2d::BuildArgSet& arg);
    MassDrawPane(const MassDrawPane& other);
    ~MassDrawPane() override = default;

    void initialize(sead::Heap* heap, s32 num);

    void Calculate(nn::ui2d::DrawInfo& draw_info, CalculateContext& context,
                   bool force_dirty) override;
    void DrawSelf(nn::ui2d::DrawInfo& draw_info, nn::gfx::CommandBuffer& command_buffer) override;

private:
    /* 0x108 */ agl::TextureData mTextureData;
    /* 0x230 */ sead::Buffer<u8> mAlphas;
    /* 0x240 */ sead::Buffer<u8> mPatterns;
    /* 0x250 */ sead::Buffer<sead::Vector2f> mPositions;
    /* 0x260 */ bool mIsTextureDataInitialized = false;
};
static_assert(sizeof(MassDrawPane) == 0x270);

}  // namespace eui
