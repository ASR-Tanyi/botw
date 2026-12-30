#pragma once

#include <basis/seadTypes.h>
#include <new>
#include <nn/font/font_Util.h>
#include <nn/gfx/gfx_CommandBuffer.h>
#include <nn/gfx/gfx_Device.h>
#include <nn/ui2d/ui2d_AnimTransform.h>
#include <nn/ui2d/ui2d_Types.h>
#include <nn/util/util_IntrusiveList.h>

namespace nn::font {
template <typename CharType>
class TagProcessorBase;
}

namespace nn::ui2d {

struct BuildArgSet;
struct BuildResSet;
class BuildResultInformation;
class DrawInfo;
class GroupContainer;
class Pane;
class ResourceAccessor;

class Layout {
public:
    NN_RUNTIME_TYPEINFO_BASE()

    struct PartsBuildDataSet;

    using AnimTransformList = util::IntrusiveList<
        AnimTransform, util::IntrusiveListMemberNodeTraits<AnimTransform, &AnimTransform::m_Link>>;

    Layout();
    virtual ~Layout();

    void Finalize(gfx::Device* device);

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

    template <typename T>
    static T* AllocateAndConstruct() {
        void* memory = AllocateMemory(sizeof(T));
        if (!memory)
            return nullptr;
        return new (memory) T;
    }

    Pane* GetRootPane() const { return m_pRootPane; }
    GroupContainer* GetGroupContainer() const { return m_pGroupContainer; }
    const char* GetName() const { return m_pName; }
    ResourceAccessor* GetResourceAccessor() const { return m_pResourceAccessor; }
    AnimTransformList& GetAnimTransformList() { return m_AnimTransformList; }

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

private:
    /* 0x08 */ AnimTransformList m_AnimTransformList;
    /* 0x18 */ Pane* m_pRootPane;
    /* 0x20 */ GroupContainer* m_pGroupContainer;
    /* 0x28 */ Size m_LayoutSize;
    /* 0x30 */ const char* m_pName;
    /* 0x38 */ font::TagProcessorBase<u16>* m_pTagProcessor;
    /* 0x40 */ ResourceAccessor* m_pResourceAccessor;
    /* 0x48 */ util::IntrusiveListNode m_PartsPaneList;
    /* 0x58 */ void* _58;
};
static_assert(sizeof(Layout) == 0x60);

}  // namespace nn::ui2d
