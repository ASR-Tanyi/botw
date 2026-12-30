#pragma once

#include <basis/seadTypes.h>
#include <new>
#include <nn/font/font_Font.h>
#include <nn/font/font_Util.h>
#include <nn/gfx/gfx_CommandBuffer.h>
#include <nn/gfx/gfx_Device.h>
#include <nn/ui2d/ui2d_AnimResource.h>
#include <nn/ui2d/ui2d_AnimTransform.h>
#include <nn/ui2d/ui2d_Parts.h>
#include <nn/ui2d/ui2d_Types.h>
#include <nn/util/util_IntrusiveList.h>
#include <utility>

namespace nn::font {
template <typename CharType>
class TagProcessorBase;
}

namespace nn::ui2d {

struct BuildArgSet;
struct BuildResSet;
class DrawInfo;
class GroupContainer;
class Pane;
class ResourceAccessor;
class TextSearcher;

using AllocateFunction = void* (*)(size_t size, size_t alignment, void* user_data);
using FreeFunction = void (*)(void* ptr, void* user_data);

/// Sets the functions that provide the memory of layouts.
void Initialize(AllocateFunction allocate, FreeFunction free, void* user_data);

// 0x00000071025f8510 (the name is unofficial)
extern void* g_pAllocatorUserData;
inline void* GetAllocatorUserData() {
    return g_pAllocatorUserData;
}

/// The sizes of the buffers that a layout needs.
struct BuildResultInformation {
    size_t requiredUi2dConstantBufferSize;
    size_t requiredFontConstantBufferSize;
};

class Layout {
public:
    struct BuildOption {
        BuildOption() : isPublicSearchOnly(false) {}

        bool isPublicSearchOnly;
    };

    NN_RUNTIME_TYPEINFO_BASE()

    struct PartsBuildDataSet {
        /* 0x00 */ s32 propertyCount;
        /* 0x08 */ const void* pPropertyTable;
        /* 0x10 */ Parts* pPartsPane;
    };

    using AnimTransformList = util::IntrusiveList<
        AnimTransform, util::IntrusiveListMemberNodeTraits<AnimTransform, &AnimTransform::m_Link>>;

    using PartsPaneList =
        util::IntrusiveList<Parts, util::IntrusiveListMemberNodeTraits<Parts, &Parts::m_PartsLink>>;

    Layout();
    virtual ~Layout();

    void Finalize(gfx::Device* device);

    /// @param name  The file name of the layout.
    bool BuildWithName(BuildResultInformation* info, gfx::Device* device,
                       ResourceAccessor* accessor, ControlCreator* control_creator,
                       TextSearcher* text_searcher, const BuildOption& option, const char* name,
                       bool is_cloned);
    font::Rectangle GetLayoutRect() const;

    virtual void DeleteAnimTransform(AnimTransform* anim);
    virtual void BindAnimation(AnimTransform* anim);
    virtual void UnbindAnimation(AnimTransform* anim);
    virtual void UnbindAnimation(Pane* pane);
    virtual void UnbindAllAnimation();
    virtual bool BindAnimationAuto(gfx::Device* device, const void* resource);
    virtual void Animate();
    virtual void UpdateAnimFrame(f32 progress_frame);
    virtual void AnimateAndUpdateAnimFrame(f32 progress_frame);
    virtual void Calculate(DrawInfo& draw_info, bool force_dirty);
    virtual void Draw(DrawInfo& draw_info, gfx::CommandBuffer& command_buffer);
    virtual void SetTagProcessor(font::TagProcessorBase<u16>* tag_processor);

    static void SetAllocator(void* (*allocate)(size_t, size_t, void*), void (*free)(void*, void*),
                             void* user_data);
    static void* AllocateMemory(size_t size, size_t alignment);
    static void* AllocateMemory(size_t size) { return AllocateMemory(size, DefaultAlignment); }
    static void FreeMemory(void* ptr);

    static constexpr size_t DefaultAlignment = 4;

    template <typename T, typename... Args>
    static T* AllocateAndConstruct(Args&&... args) {
        void* memory = AllocateMemory(sizeof(T));
        if (!memory)
            return nullptr;
        if constexpr (sizeof...(Args) == 0)
            return new (memory) T;
        else
            return new (memory) T(std::forward<Args>(args)...);
    }

    template <typename T, typename... Args>
    static T* AllocateAndConstructAligned(Args&&... args) {
        void* memory = AllocateMemory(sizeof(T), alignof(T));
        if (!memory)
            return nullptr;
        if constexpr (sizeof...(Args) == 0)
            return new (memory) T;
        else
            return new (memory) T(std::forward<Args>(args)...);
    }

    template <typename T>
    T* CreateAnimTransform(gfx::Device* device, const AnimResource& resource) {
        const ResAnimationBlock* block = resource.GetResourceBlock();
        if (!block)
            return nullptr;

        T* anim = AllocateAndConstruct<T>();
        if (anim) {
            m_AnimTransformList.push_back(*anim);
            anim->SetResource(device, m_pResourceAccessor, block);
        }
        return anim;
    }

    template <typename T>
    T* CreateAnimTransform(gfx::Device* device, const AnimResource& resource, u16 anim_num) {
        const ResAnimationBlock* block = resource.GetResourceBlock();
        if (!block)
            return nullptr;

        T* anim = AllocateAndConstruct<T>();
        if (anim) {
            m_AnimTransformList.push_back(*anim);
            anim->SetResource(device, m_pResourceAccessor, block, anim_num);
        }
        return anim;
    }

    const void* GetLayoutResourceData(const char* name) const;
    const void* GetAnimResourceData(const char* tag_name) const;
    Parts* FindPartsPaneByName(const char* name);

    Pane* GetRootPane() const { return m_pRootPane; }
    void SetRootPane(Pane* pane) { m_pRootPane = pane; }
    GroupContainer* GetGroupContainer() const { return m_pGroupContainer; }
    const Size& GetLayoutSize() const { return m_LayoutSize; }
    const char* GetName() const { return m_pName; }
    ResourceAccessor* GetResourceAccessor() const { return m_pResourceAccessor; }
    AnimTransformList& GetAnimTransformList() { return m_AnimTransformList; }
    PartsPaneList& GetPartsPaneList() { return m_PartsPaneList; }
    const PartsPaneList& GetPartsPaneList() const { return m_PartsPaneList; }

protected:
    virtual bool BuildImpl(BuildResultInformation* info, gfx::Device* device, const void* resource,
                           ResourceAccessor* accessor, const BuildArgSet& arg,
                           const PartsBuildDataSet* parts_data);
    virtual bool BuildPartsImpl(BuildResultInformation* info, gfx::Device* device,
                                const void* resource, const PartsBuildDataSet* parts_data,
                                BuildArgSet& arg, BuildResSet& res, u32 parts_pane_count);
    virtual Pane* BuildPaneObj(BuildResultInformation* info, gfx::Device* device, u32 kind,
                               const void* block, const void* override_block,
                               const BuildArgSet& arg);
    virtual Layout* BuildPartsLayout(BuildResultInformation* info, gfx::Device* device,
                                     const char* name, const PartsBuildDataSet& parts_data,
                                     const BuildArgSet& arg);
    virtual void CalculateImpl(DrawInfo& draw_info, bool force_dirty);

    /* 0x08 */ AnimTransformList m_AnimTransformList;
    /* 0x18 */ Pane* m_pRootPane;
    /* 0x20 */ GroupContainer* m_pGroupContainer;
    /* 0x28 */ Size m_LayoutSize;
    /* 0x30 */ const char* m_pName;
    /* 0x38 */ font::TagProcessorBase<u16>* m_pTagProcessor;
    /* 0x40 */ ResourceAccessor* m_pResourceAccessor;
    /* 0x48 */ PartsPaneList m_PartsPaneList;
    /* 0x58 */ void* _58;
};
static_assert(sizeof(Layout) == 0x60);

}  // namespace nn::ui2d
