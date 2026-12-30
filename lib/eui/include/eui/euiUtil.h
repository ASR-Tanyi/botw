#pragma once

#include <basis/seadTypes.h>
#include <math/seadBoundBox.h>
#include <math/seadVector.h>
#include <nn/ui2d/ui2d_Pane.h>
#include <prim/seadStringBuilder.h>

namespace sead {
class Heap;
}

namespace eui {

class LayoutEx;

/// Provides the memory that is used by nn::ui2d.
class NwAllocator {
public:
    static void initialize(sead::Heap* heap);
    static void finalize();
    static void* ui2dAllocateFunction(size_t size, size_t alignment, void* user_data);
    static void ui2dDeallocateFunction(void* ptr, void* user_data);
};

sead::Heap* GetNwAllocatorHeap();

void CalcPaneBoundBox(sead::BoundBox2f* bound, const nn::ui2d::Pane& pane);

void IteratePaneForRequestCapture(nn::ui2d::Pane* pane);
void IteratePaneForSetupPaneAfterBuild(nn::ui2d::Pane* pane, LayoutEx* layout);
// 0x0000007100bee4d4
void sub_7100BEE4D4(nn::ui2d::Pane* pane, LayoutEx* layout);
void SetupPaneAfterBuild(nn::ui2d::Pane* pane, LayoutEx* layout);
void AdjustPaneSizeToTextSize(nn::ui2d::Pane* pane, LayoutEx* layout);

/// Creates the label of the message that corresponds to a pane.
void CreateLayoutItemUniqueName(sead::StringBuilderBase<char>* builder, const char* name,
                                const LayoutEx* layout);
void AppendLayoutItemUniqueName(sead::StringBuilderBase<char>* builder, const char* name,
                                const LayoutEx* layout);
void CreateLayoutItemUniqueNameByPath(sead::StringBuilderBase<char>* builder, const char* path,
                                      const LayoutEx* layout);

/// Gets the position of a pane in screen space.
inline void GetPanePosition(sead::Vector2f* pos, const nn::ui2d::Pane& pane) {
    const auto& mtx = pane.GetGlobalMatrix();
    pos->set(mtx.m[0][3], mtx.m[1][3]);
}

/// Checks whether two names are the same. At most 64 characters are compared.
inline bool IsEqualName(const char* a, const char* b) {
    for (s32 i = 0; i < 64; ++i) {
        if (a[i] != b[i])
            return false;
        if (a[i] == '\0')
            return true;
    }
    return true;
}

}  // namespace eui
