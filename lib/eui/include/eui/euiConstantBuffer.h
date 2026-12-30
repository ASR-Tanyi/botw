#pragma once

#include <nn/font/font_GpuBuffer.h>
#include <nn/gfx/gfx_MemoryPool.h>

namespace nn::ui2d {
class DrawInfo;
}

namespace sead {
class Heap;
}

namespace eui {

/// The memory for the shader parameters of all layouts.
class ConstantBuffer {
public:
    struct InitConfig {
        InitConfig();

        size_t ui2d_buffer_size;
        size_t font_buffer_size;
        /// Whether several threads can write into the buffers.
        bool is_thread_safe;
    };

    ConstantBuffer();

    void initialize(sead::Heap* heap, const InitConfig& config);
    void map();
    void unmap();
    void setToDrawInfo(nn::ui2d::DrawInfo* draw_info);

    /// Must be called when the next frame is about to be drawn.
    void swap() { mBufferIdx = 1 - mBufferIdx; }

private:
    using MemoryPool = nn::gfx::detail::MemoryPoolImpl<nn::gfx::DefaultApi>;

    /* 0x000 */ MemoryPool mMemoryPool;
    /* 0x120 */ nn::font::GpuBuffer mUi2dBuffer;
    /* 0x160 */ nn::font::GpuBuffer mFontBuffer;
    /* 0x1a0 */ void* mMemory = nullptr;
    /* 0x1a8 */ s8 mBufferIdx = 0;
    /* 0x1a9 */ bool mIsUi2dBufferInitialized = false;
    /* 0x1aa */ bool mIsFontBufferInitialized = false;
};
static_assert(sizeof(ConstantBuffer) == 0x1b0);

}  // namespace eui
