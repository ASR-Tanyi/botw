#include "eui/euiScissorPane.h"
#include <gfx/seadFrameBuffer.h>
#include <gfx/seadViewport.h>
#include <math/seadMathCalcCommon.h>
#include "eui/euiDrawInfoEx.h"
#include "eui/euiUtil.h"

namespace eui {

ScissorPane::ScissorPane(const nn::ui2d::ResPane* block, const nn::ui2d::BuildArgSet& arg)
    : Pane(block, arg) {}

ScissorPane::ScissorPane(const ScissorPane& other) : Pane(other) {}

// NON_MATCHING: the base position is loaded too late
void ScissorPane::Draw(nn::ui2d::DrawInfo& draw_info, nn::gfx::CommandBuffer& command_buffer) {
    auto& draw_info_ex = static_cast<DrawInfoEx&>(draw_info);
    if (IsVisible()) {
        const auto* info = draw_info_ex.getRenderBufferInfo();
        if (info && GetGlobalAlpha() != 0) {
            DrawInfoEx::RenderBufferInfo new_info = *info;
            const auto& frame_buffer = *new_info.frame_buffer;
            sead::Viewport scissor(frame_buffer);
            new_info.scissor = &scissor;

            f32 half_width = sead::Mathf::abs(GetSize().width * GetGlobalMatrix().m[0][0]) * 0.5f;
            f32 half_height = sead::Mathf::abs(GetSize().height * GetGlobalMatrix().m[1][1]) * 0.5f;
            f32 x = GetGlobalMatrix().m[0][3];
            f32 y = GetGlobalMatrix().m[1][3];
            switch (GetBasePositionX()) {
            case HorizontalPosition_Left:
                x += half_width;
                break;
            case HorizontalPosition_Right:
                x -= half_width;
                break;
            default:
                break;
            }
            switch (GetBasePositionY()) {
            case VerticalPosition_Top:
                y -= half_height;
                break;
            case VerticalPosition_Bottom:
                y += half_height;
                break;
            default:
                break;
            }

            // The origin of panes is the center of the screen.
            const auto& screen_size = info->frame_buffer->getVirtualSize();
            x += screen_size.x * 0.5f;
            y += screen_size.y * 0.5f;

            sead::Vector2f min(x - half_width, y - half_height);
            sead::Vector2f max(x + half_width, y + half_height);
            if (min.x < 0.0f)
                min.x = 0.0f;
            if (min.y < 0.0f)
                min.y = 0.0f;
            if (max.x > screen_size.x)
                max.x = screen_size.x;
            if (max.y > screen_size.y)
                max.y = screen_size.y;
            if (max.x - min.x >= screen_size.x) {
                min.x = 0.0f;
                max.x = screen_size.x;
            }
            if (max.y - min.y >= screen_size.y) {
                min.y = 0.0f;
                max.y = screen_size.y;
            }
            scissor.set(min, max);

            if (!(min.x > max.x || min.y > max.y)) {
                scissor.applyScissor(new_info.draw_context, frame_buffer);
                draw_info_ex.setRenderBufferInfo(&new_info);
                Pane::Draw(draw_info, command_buffer);
                draw_info_ex.setRenderBufferInfo(info);
                info->viewport->applyScissor(info->draw_context, *info->frame_buffer);
            }
            return;
        }
    }

    Pane::Draw(draw_info, command_buffer);
}

}  // namespace eui
