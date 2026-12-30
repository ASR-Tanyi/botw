#pragma once

// TODO: move this to sead.

namespace sead {

class DrawContext;

/// The state of the GPU that does not depend on shaders (blending, depth test...)
class GraphicsContext {
public:
    GraphicsContext();
    virtual ~GraphicsContext();

    void apply(DrawContext* draw_context) const;

    // TODO: members
};

}  // namespace sead
