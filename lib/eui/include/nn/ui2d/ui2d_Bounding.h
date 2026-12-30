/**
 * @file ui2d_Bounding.h
 * @brief Pane that is only used for hit tests.
 */

#pragma once

#include <basis/seadTypes.h>
#include <nn/ui2d/ui2d_Pane.h>
#include <nn/ui2d/ui2d_Types.h>

namespace nn::ui2d {

struct ResBounding;

class Bounding : public Pane {
public:
    NN_RUNTIME_TYPEINFO(Pane)

    Bounding(const ResBounding* block, const ResBounding* override_block, const BuildArgSet& arg);
    Bounding(const Bounding& other);
    ~Bounding() override;

    void DrawSelf(DrawInfo& draw_info, gfx::CommandBuffer& command_buffer) override;
};
static_assert(sizeof(Bounding) == 0xe0);

}  // namespace nn::ui2d
