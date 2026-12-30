#include <heap/seadHeap.h>
#include <nn/ui2d/ui2d_Layout.h>
#include "eui/euiUtil.h"

namespace eui {

void NwAllocator::initialize(sead::Heap* heap) {
    nn::ui2d::Initialize(ui2dAllocateFunction, ui2dDeallocateFunction, heap);
}

void* NwAllocator::ui2dAllocateFunction(size_t size, size_t alignment, void* user_data) {
    return static_cast<sead::Heap*>(user_data)->tryAlloc(size, alignment);
}

void NwAllocator::ui2dDeallocateFunction(void* ptr, void* user_data) {
    static_cast<sead::Heap*>(user_data)->free(ptr);
}

void NwAllocator::finalize() {
    nn::ui2d::Initialize(nullptr, nullptr, nullptr);
}

}  // namespace eui
