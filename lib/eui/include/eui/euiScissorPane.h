#pragma once

#include <nn/ui2d/ui2d_Pane.h>

namespace eui {

/// A pane that hides the parts of its children that are outside of the pane.
class ScissorPane : public nn::ui2d::Pane {
public:
    NN_RUNTIME_TYPEINFO(nn::ui2d::Pane)

    ScissorPane(const nn::ui2d::ResPane* block, const nn::ui2d::BuildArgSet& arg);
    ScissorPane(const ScissorPane& other);
    ~ScissorPane() override = default;

    void Draw(nn::ui2d::DrawInfo& draw_info, nn::gfx::CommandBuffer& command_buffer) override;
};
static_assert(sizeof(ScissorPane) == 0xe0);

}  // namespace eui
