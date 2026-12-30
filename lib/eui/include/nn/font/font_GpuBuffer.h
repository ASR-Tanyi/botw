/**
 * @file font_GpuBuffer.h
 * @brief Buffers that are written by the CPU while others are read by the GPU.
 */

#pragma once

#include <basis/seadTypes.h>
#include <nn/gfx/gfx_Device.h>
#include <nn/gfx/gfx_MemoryPool.h>

namespace nn::font {

class GpuBuffer {
public:
    using AllocateFunction = void* (*)(size_t size, size_t alignment, void* user_data);

    struct InitializeArg {
        void SetDefault() {
            gpuAccessFlags = 0;
            bufferSize = 0;
            bufferCount = 1;
            pMemoryPool = nullptr;
            memoryPoolOffset = 0;
            pAllocateFunction = nullptr;
            pUserData = nullptr;
            isAtomicOperationEnabled = false;
            _39 = false;
        }

        s32 gpuAccessFlags;
        size_t bufferSize;
        s32 bufferCount;
        gfx::detail::MemoryPoolImpl<gfx::DefaultApi>* pMemoryPool;
        ptrdiff_t memoryPoolOffset;
        AllocateFunction pAllocateFunction;
        void* pUserData;
        bool isAtomicOperationEnabled;
        bool _39;
    };

    GpuBuffer() {}

    bool Initialize(gfx::Device* device, const InitializeArg& arg);
    void Finalize(gfx::Device* device, void (*free)(void* ptr, void* user_data), void* user_data);
    void Map(s32 index);
    void Unmap();
    void SetGpuBufferIndex(s32 index) { m_GpuBufferIndex = index; }

private:
    /* 0x00 */ u32 m_Flags = 0;
    /* 0x08 */ void* m_pBuffers = nullptr;
    /* 0x10 */ size_t m_Size = 0;
    /* 0x18 */ size_t m_Alignment = 1;
    /* 0x20 */ s32 m_Count = 0;
    /* 0x24 */ s32 m_MappedBufferIndex = -1;
    /* 0x28 */ s32 m_GpuBufferIndex = 0;
    /* 0x30 */ void* m_pMappedPointer = nullptr;
    /* 0x38 */ u64 m_UsedSize;
};
static_assert(sizeof(GpuBuffer) == 0x40);

}  // namespace nn::font
