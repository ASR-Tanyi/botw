/**
 * @file ui2d_Window.h
 * @brief Pane that has a frame.
 */

#pragma once

#include <basis/seadTypes.h>
#include <nn/ui2d/ui2d_Pane.h>
#include <nn/ui2d/ui2d_Types.h>

namespace nn::ui2d {

class BuildResultInformation;
struct ResWindow;

struct WindowFrameSize {
    u16 left;
    u16 right;
    u16 top;
    u16 bottom;
};

class Window : public Pane {
public:
    NN_RUNTIME_TYPEINFO(Pane)

    enum WindowKind {
        WindowKind_Around = 0,
        WindowKind_Horizontal = 1,
        WindowKind_HorizontalNoContent = 2,
    };

    Window(BuildResultInformation* info, gfx::Device* device, const ResWindow* block,
           const ResWindow* override_block, const BuildArgSet& arg);
    Window(const Window& other, gfx::Device* device);
    ~Window() override;

    void Finalize(gfx::Device* device) override;
    util::Unorm8x4 GetVertexColor(s32 idx) const override;
    void SetVertexColor(s32 idx, const util::Unorm8x4& value) override;
    u8 GetVertexColorElement(s32 idx) const override;
    void SetVertexColorElement(s32 idx, u8 value) override;
    u8 GetMaterialCount() const override;
    Material* GetMaterial(s32 idx) const override;
    Material* FindMaterialByName(const char* name, bool recursive) override;
    const Material* FindMaterialByName(const char* name, bool recursive) const override;
    void Calculate(DrawInfo& draw_info, CalculateContext& context, bool force_dirty) override;
    void DrawSelf(DrawInfo& draw_info, gfx::CommandBuffer& command_buffer) override;

    const WindowFrameSize& GetFrameSize() const { return m_FrameSize; }
    WindowKind GetWindowKind() const { return WindowKind(m_WindowKind); }

private:
    /* 0xda */ u16 m_ContentInflation[4];
    /* 0xe2 */ WindowFrameSize m_FrameSize;
    /* 0xf0 */ util::Unorm8x4 m_VertexColors[4];
    /* 0x100 */ void* _100[2];
    /* 0x110 */ u8 m_WindowKind;
    /* 0x111 */ u8 m_FrameCount;
    /* 0x112 */ u8 m_WindowFlags;
    /* 0x118 */ void* m_Frames;
    /* 0x120 */ Material* m_pMaterial;
    /* 0x128 */ void* _128;
    /* 0x130 */ u32 _130;
};
static_assert(sizeof(Window) == 0x140);

}  // namespace nn::ui2d
