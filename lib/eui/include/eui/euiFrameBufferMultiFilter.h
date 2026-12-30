#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace agl {
class TextureData;
}

namespace nn::ui2d {
class Pane;
class TextureInfo;
}  // namespace nn::ui2d

namespace sead {
class Heap;
}

namespace eui {

class DrawInfoEx;
class LayoutEx;
class PictureEx;
class WindowEx;

/// Applies filters to the part of the frame buffer that is behind a pane.
class FrameBufferMultiFilter {
public:
    FrameBufferMultiFilter();
    virtual ~FrameBufferMultiFilter();

    void initialize(sead::Heap* heap, const nn::ui2d::Pane& pane, LayoutEx* layout);

    /// @return null if the pane is not visible.
    const agl::TextureData* captureAndFilter(const nn::ui2d::Pane& pane, DrawInfoEx& draw_info);
    void applyTextureDataToPictureMaterial(PictureEx* pane, nn::ui2d::TextureInfo* info,
                                           const agl::TextureData* texture,
                                           const DrawInfoEx& draw_info);
    void applyTextureDataToWindowMaterial(WindowEx* pane, nn::ui2d::TextureInfo* info,
                                          const agl::TextureData* texture,
                                          const DrawInfoEx& draw_info);
    void freeResultTexture(const agl::TextureData* texture);

private:
    u8 _8[0x1f0];
};
static_assert(sizeof(FrameBufferMultiFilter) == 0x1f8);

}  // namespace eui
