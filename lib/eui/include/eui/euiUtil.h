#pragma once

#include <basis/seadTypes.h>
#include <gfx/nin/seadGraphicsNvn.h>
#include <math/seadBoundBox.h>
#include <math/seadVector.h>
#include <nn/gfx/gfx_DescriptorSlot.h>
#include <nn/gfx/gfx_Device.h>
#include <nn/gfx/gfx_Sampler.h>
#include <nn/gfx/gfx_Texture.h>
#include <nn/ui2d/ui2d_Group.h>
#include <nn/ui2d/ui2d_Pane.h>
#include <prim/seadDelegate.h>
#include <prim/seadStringBuilder.h>
#include "message/seadMessageSet.h"

namespace nn::ui2d {
class DrawInfo;
struct TexMap;
class TextureInfo;
}  // namespace nn::ui2d

namespace sead {
class Heap;
}

namespace eui {

class LayoutEx;
class MessageString;

/// Provides the memory that is used by nn::ui2d.
class NwAllocator {
public:
    static void initialize(sead::Heap* heap);
    static void finalize();
    static void* ui2dAllocateFunction(size_t size, size_t alignment, void* user_data);
    static void ui2dDeallocateFunction(void* ptr, void* user_data);
};

sead::Heap* GetNwAllocatorHeap();

/// Callbacks that manage the descriptor slots of textures and samplers.
bool RegisterSlotForTexture(nn::gfx::DescriptorSlot* slot,
                            const nn::gfx::TTextureView<nn::gfx::DefaultApi>& view,
                            void* user_data);
bool RegisterSlotForSampler(nn::gfx::DescriptorSlot* slot,
                            const nn::gfx::TSampler<nn::gfx::DefaultApi>& sampler, void* user_data);
void UnregisterSlotForTexture(nn::gfx::DescriptorSlot* slot,
                              const nn::gfx::TTextureView<nn::gfx::DefaultApi>& view,
                              void* user_data);
void UnregisterSlotForSampler(nn::gfx::DescriptorSlot* slot,
                              const nn::gfx::TSampler<nn::gfx::DefaultApi>& sampler,
                              void* user_data);

inline nn::gfx::Device* GetGfxDevice() {
    // TODO: this is a member of sead::GraphicsNvn.
    const uintptr_t graphics = reinterpret_cast<uintptr_t>(sead::Graphics::instance());
    return *reinterpret_cast<nn::gfx::Device**>(graphics + 0x48);
}

/// Checks the type of an object that has runtime type information.
template <typename T, typename U>
inline bool IsType(const U* obj) {
    const nn::font::detail::RuntimeTypeInfo* target = T::GetRuntimeTypeInfoStatic();
    if (!obj)
        return false;
    for (auto* info = obj->GetRuntimeTypeInfo(); info; info = info->m_ParentTypeInfo) {
        if (info == target)
            return true;
    }
    return false;
}

const nn::ui2d::ResExtUserData* FindExtUserDataFromList(const nn::ui2d::ResExtUserDataList* list,
                                                        const char* name);

nn::ui2d::Pane* ClonePaneTree(const nn::ui2d::Pane* pane, LayoutEx* layout, bool a3);
nn::ui2d::Group* CloneGroup(const nn::ui2d::Group& group, nn::ui2d::Pane* root_pane);

/// Calls the callback for all tags that do not belong to one of the predefined groups.
void ProcessMessageAppTag(const MessageString& message,
                          sead::IDelegate1<const sead::MessageSet<char16>::TagInfo*>* callback);

void CalcPaneBoundBox(sead::BoundBox2f* bound, const nn::ui2d::Pane& pane);

void IteratePaneForRequestCapture(nn::ui2d::Pane* pane);
void IteratePaneForSetupPaneAfterBuild(nn::ui2d::Pane* pane, LayoutEx* layout);
// 0x0000007100bee3c8 (the name is unofficial)
void SetupPaneForCapture(nn::ui2d::Pane* pane, LayoutEx* layout);
// 0x0000007100bee4d4 (the name is unofficial)
void IteratePaneForFreeCapture(nn::ui2d::Pane* pane, LayoutEx* layout);
// 0x0000007100bee564 (the name is unofficial)
void FreeCapture(nn::ui2d::Pane* pane);

/// If a pane contains two panes that are next to each other, the pair is centered.
void CenteringPanePair(nn::ui2d::Pane* pane);
/// Makes a pane display the texture of a capture pane.
void ApplyCaptureUse(nn::ui2d::Pane* pane, LayoutEx* layout);
void ApplyDynamicCaptureUse(nn::ui2d::Pane* pane, LayoutEx* layout);

/// @param path  The names of the parts layouts and of the pane separated by slashes. The path is
/// relative
///              to the layout unless it begins with a slash.
/// @param pane_layout  [out] The layout that contains the pane.
nn::ui2d::Pane* FindPaneByPath(const char* path, LayoutEx* layout, LayoutEx** pane_layout);

void SetupDrawInfoOrtho(nn::ui2d::DrawInfo* draw_info, const nn::ui2d::Size& size);
void SetupDrawInfoPerspective(nn::ui2d::DrawInfo* draw_info, const nn::ui2d::Size& size, f32 fovy);

void SetTextureInfoFromTexMap(nn::ui2d::TextureInfo* info, const nn::ui2d::TexMap& tex_map);
void SetupPaneAfterBuild(nn::ui2d::Pane* pane, LayoutEx* layout);
void AdjustPaneSizeToTextSize(nn::ui2d::Pane* pane, LayoutEx* layout);

/// Replaces a texture of all materials of a pane.
void ApplyTextureInfoToMaterial(nn::ui2d::Pane* pane, const nn::ui2d::TextureInfo& info,
                                s32 tex_map_idx);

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

/// Checks whether two names are the same.
inline bool IsEqualName(const char* a, const char* b, s32 max_length = 64) {
    for (s32 i = 0; i < max_length; ++i) {
        if (a[i] != b[i])
            return false;
        if (a[i] == '\0')
            return true;
    }
    return true;
}

}  // namespace eui
