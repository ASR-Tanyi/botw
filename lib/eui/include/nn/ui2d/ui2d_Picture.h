/**
 * @file ui2d_Picture.h
 * @brief Pane that displays textures.
 */

#pragma once

#include <basis/seadTypes.h>
#include <nn/ui2d/ui2d_Pane.h>
#include <nn/ui2d/ui2d_Types.h>

namespace nn::ui2d {

class BuildResultInformation;
class TextureInfo;
struct ResPicture;

class Picture : public Pane {
public:
    NN_RUNTIME_TYPEINFO(Pane)

    Picture(BuildResultInformation* info, gfx::Device* device, const ResPicture* block,
            const ResPicture* override_block, const BuildArgSet& arg);
    Picture(const Picture& other, gfx::Device* device);
    ~Picture() override;

    void Finalize(gfx::Device* device) override;
    util::Unorm8x4 GetVertexColor(s32 idx) const override;
    void SetVertexColor(s32 idx, const util::Unorm8x4& value) override;
    u8 GetVertexColorElement(s32 idx) const override;
    void SetVertexColorElement(s32 idx, u8 value) override;
    u8 GetMaterialCount() const override;
    Material* GetMaterial(s32 idx) const override;
    void Calculate(DrawInfo& draw_info, CalculateContext& context, bool force_dirty) override;
    void DrawSelf(DrawInfo& draw_info, gfx::CommandBuffer& command_buffer) override;

    virtual void Append(const TextureInfo& texture);

private:
    /* 0xe0 */ Material* m_pMaterial;
    /* 0xe8 */ util::Unorm8x4 m_VertexColors[4];
    /* 0xf8 */ u8 _f8[0x10];
};
static_assert(sizeof(Picture) == 0x110);

}  // namespace nn::ui2d
