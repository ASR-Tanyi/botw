#include "eui/euiConstantBuffer.h"
#include <heap/seadHeap.h>
#include <nn/gfx/gfx_MemoryPoolInfo.h>
#include <nn/ui2d/ui2d_DrawInfo.h>
#include "eui/euiUtil.h"

namespace eui {

// The GPU reads one of the buffers while the CPU writes the other one.
constexpr s32 cNumBuffers = 2;

ConstantBuffer::InitConfig::InitConfig()
    : ui2d_buffer_size(0x100000), font_buffer_size(0x100000), is_thread_safe(false) {}

ConstantBuffer::ConstantBuffer() = default;

void ConstantBuffer::initialize(sead::Heap* heap, const InitConfig& config) {
    auto* device = GetGfxDevice();

    nn::gfx::MemoryPoolInfo pool_info;
    pool_info.SetDefault();
    pool_info.SetMemoryPoolProperty(0x22);
    size_t size = config.ui2d_buffer_size + config.font_buffer_size;
    const size_t granularity = MemoryPool::GetPoolMemorySizeGranularity(device, pool_info);
    size = (size + granularity - 1) & -granularity;
    const size_t alignment = MemoryPool::GetPoolMemoryAlignment(device, pool_info);
    if (size != 0) {
        size *= cNumBuffers;
        mMemory = heap->tryAlloc(size, alignment);
        pool_info.SetPoolMemory(mMemory, size);
        mMemoryPool.Initialize(device, pool_info);
    }

    ptrdiff_t offset = 0;
    if (config.ui2d_buffer_size != 0) {
        nn::font::GpuBuffer::InitializeArg arg;
        arg.SetDefault();
        arg.gpuAccessFlags = 0x10;
        arg.bufferSize = config.ui2d_buffer_size;
        arg.bufferCount = cNumBuffers;
        arg.pMemoryPool = &mMemoryPool;
        arg.memoryPoolOffset = offset;
        arg.pAllocateFunction = NwAllocator::ui2dAllocateFunction;
        arg.pUserData = heap;
        arg.isAtomicOperationEnabled = config.is_thread_safe;
        mUi2dBuffer.Initialize(device, arg);
        offset = config.ui2d_buffer_size * cNumBuffers;
        mIsUi2dBufferInitialized = true;
    }

    if (config.font_buffer_size != 0) {
        nn::font::GpuBuffer::InitializeArg arg;
        arg.SetDefault();
        arg.gpuAccessFlags = 0x10;
        arg.bufferSize = config.font_buffer_size;
        arg.bufferCount = cNumBuffers;
        arg.pMemoryPool = &mMemoryPool;
        arg.memoryPoolOffset = offset;
        arg.pAllocateFunction = NwAllocator::ui2dAllocateFunction;
        arg.pUserData = heap;
        arg.isAtomicOperationEnabled = config.is_thread_safe;
        mFontBuffer.Initialize(device, arg);
        mIsFontBufferInitialized = true;
    }
}

void ConstantBuffer::map() {
    if (mIsUi2dBufferInitialized) {
        mUi2dBuffer.Unmap();
        mUi2dBuffer.SetGpuBufferIndex(mBufferIdx);
        mUi2dBuffer.Map(mBufferIdx);
    }
    if (mIsFontBufferInitialized) {
        mFontBuffer.Unmap();
        mFontBuffer.SetGpuBufferIndex(mBufferIdx);
        mFontBuffer.Map(mBufferIdx);
    }
}

void ConstantBuffer::unmap() {}

void ConstantBuffer::setToDrawInfo(nn::ui2d::DrawInfo* draw_info) {
    draw_info->SetUi2dConstantBuffer(&mUi2dBuffer);
    draw_info->SetFontConstantBuffer(&mFontBuffer);
}

}  // namespace eui
