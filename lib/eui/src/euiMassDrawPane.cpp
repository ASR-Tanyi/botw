#include "eui/euiMassDrawPane.h"
#include <math/seadMathCalcCommon.h>
#include "eui/euiUtil.h"

namespace eui {

namespace {

template <typename T>
void CopyBuffer(sead::Buffer<T>* dst, const sead::Buffer<T>& src) {
    if (dst == &src)
        return;

    const s32 num = sead::Mathi::min(src.size(), dst->size());
    const T* src_ptr = src.getBufferPtr();
    T* dst_ptr = dst->getBufferPtr();
    for (s32 i = 0; i < num; ++i)
        dst_ptr[i] = src_ptr[i];
}

}  // namespace

MassDrawPane::MassDrawPane(const nn::ui2d::ResPicture* block,
                           const nn::ui2d::ResPicture* override_block,
                           const nn::ui2d::BuildArgSet& arg)
    : PictureEx(block, override_block, arg) {}

// NON_MATCHING: the smaller size is selected differently
MassDrawPane::MassDrawPane(const MassDrawPane& other) : PictureEx(other) {
    if (other.mAlphas.isBufferReady()) {
        initialize(GetNwAllocatorHeap(), other.mAlphas.size());
        CopyBuffer(&mAlphas, other.mAlphas);
        CopyBuffer(&mPatterns, other.mPatterns);
        CopyBuffer(&mPositions, other.mPositions);
    }
}

void MassDrawPane::initialize(sead::Heap* heap, s32 num) {
    mAlphas.tryAllocBuffer(num, heap);
    mAlphas.fill(0);
    mPatterns.tryAllocBuffer(num, heap);
    mPatterns.fill(0);
    mPositions.tryAllocBuffer(num, heap);
    mPositions.fill(sead::Vector2f::zero);
}

void MassDrawPane::Calculate(nn::ui2d::DrawInfo& draw_info, CalculateContext& context,
                             bool force_dirty) {
    Pane::Calculate(draw_info, context, force_dirty);
}

// TODO: MassDrawPane::DrawSelf

}  // namespace eui
