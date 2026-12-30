/**
 * @file ui2d_DrawInfo.h
 * @brief State that is shared by the panes when they are drawn.
 */

#pragma once

#include <basis/seadTypes.h>
#include <nn/font/font_Util.h>
#include <nn/gfx/gfx_CommandBuffer.h>
#include <nn/util/util_MathTypes.h>

namespace nn::font {
class GpuBuffer;
}

namespace nn::ui2d {

class GraphicsResource;
class Layout;

class DrawInfo {
public:
    NN_RUNTIME_TYPEINFO_BASE()

    DrawInfo();
    virtual ~DrawInfo();

    void SetProjectionMtx(const util::MatrixT4x4fType& mtx);
    const util::MatrixT4x4fType& GetProjectionMtx() const { return m_ProjMtx; }
    void SetViewMtx(const util::MatrixT4x3fType& mtx) { m_ViewMtx = mtx; }
    const util::MatrixT4x3fType& GetViewMtx() const { return m_ViewMtx; }

    void SetupProgram(gfx::TCommandBuffer<gfx::DefaultApi>* command_buffer);
    void LoadProjectionMtx(f32 (*mtx)[4]);
    void LoadMtxModelView(f32 (*mtx)[4]);

    void SetGraphicsResource(GraphicsResource* resource) { m_pGraphicsResource = resource; }
    GraphicsResource* GetGraphicsResource() const { return m_pGraphicsResource; }
    void SetLayout(const Layout* layout) { m_pLayout = layout; }
    const Layout* GetLayout() const { return m_pLayout; }

    void SetUi2dConstantBuffer(font::GpuBuffer* buffer) { m_pUi2dConstantBuffer = buffer; }
    void SetFontConstantBuffer(font::GpuBuffer* buffer) { m_pFontConstantBuffer = buffer; }

    /// Must be called if the shader is changed by something else than the 2D library.
    void ResetCurrentShader() { m_IsShaderReset = true; }

    /// Sets whether the matrices of invisible panes are calculated.
    void SetInvisiblePaneCalculateMtx(bool on) { m_IsInvisiblePaneCalculateMtx = on; }
    /// Sets whether the matrices of panes that are transparent are calculated.
    void SetAlphaZeroPaneCalculateMtx(bool on) { m_IsAlphaZeroPaneCalculateMtx = on; }

private:
    /* 0x10 */ alignas(0x10) util::MatrixT4x4fType m_ProjMtx;
    /* 0x50 */ util::MatrixT4x3fType m_ViewMtx;
    /* 0x80 */ util::MatrixT4x3fType m_ModelViewMtx;
    /* 0xb0 */ util::Float2 m_LocationAdjustScale;
    /* 0xb8 */ GraphicsResource* m_pGraphicsResource;
    /* 0xc0 */ const Layout* m_pLayout;
    /* 0xc8 */ font::GpuBuffer* m_pUi2dConstantBuffer;
    /* 0xd0 */ font::GpuBuffer* m_pFontConstantBuffer;
    /* 0xd8 */ void* _d8[2];
    /* 0xe8 */ u8 _e8[7];
    /* 0xef */ bool m_IsShaderReset;
    /* 0xf0 */ u8 _f0;
    /* 0xf1 */ u8 _f1_0 : 1;
    u8 m_IsInvisiblePaneCalculateMtx : 1;
    u8 m_IsAlphaZeroPaneCalculateMtx : 1;
};
static_assert(sizeof(DrawInfo) == 0x100);

}  // namespace nn::ui2d
