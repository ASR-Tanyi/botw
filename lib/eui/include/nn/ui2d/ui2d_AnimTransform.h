/**
 * @brief Animations of panes and materials.
 */

#pragma once

#include <basis/seadTypes.h>
#include <nn/font/font_Util.h>
#include <nn/gfx/gfx_Device.h>
#include <nn/util/util_IntrusiveList.h>

namespace nn::ui2d {

class Group;
class Material;
class Pane;
class ResExtUserData;
struct ResAnimationContent;
class ResourceAccessor;

struct ResAnimationBlock {
    u8 _0[8];
    u16 frameSize;
    u8 loop;
    u8 _b;
    u16 _c;
    u16 animContNum;
};

class AnimTransform {
public:
    NN_RUNTIME_TYPEINFO_BASE()

    AnimTransform();
    virtual ~AnimTransform();

    virtual void UpdateFrame(f32 progress_frame);
    virtual void SetEnabled(bool enabled);
    virtual void Animate() = 0;
    virtual void AnimatePane(Pane* pane) = 0;
    virtual void AnimateMaterial(Material* material) = 0;
    virtual void SetResource(gfx::Device* device, ResourceAccessor* accessor,
                             const ResAnimationBlock* block) = 0;
    virtual void SetResource(gfx::Device* device, ResourceAccessor* accessor,
                             const ResAnimationBlock* block, u16 count) = 0;
    virtual void BindPane(Pane* pane, bool recursive) = 0;
    virtual void BindGroup(Group* group) = 0;
    virtual void BindMaterial(Material* material) = 0;
    virtual void ForceBindPane(Pane* pane, const Pane* source) = 0;
    virtual void UnbindPane(const Pane* pane) = 0;
    virtual void UnbindGroup(const Group* group) = 0;
    virtual void UnbindMaterial(const Material* material) = 0;
    virtual void UnbindAll() = 0;

    u16 GetFrameSize() const;
    f32 GetFrameMax() const { return f32(GetFrameSize()); }
    bool IsLoopData() const;
    bool IsWaitData() const;

    f32 GetFrame() const { return m_Frame; }
    void SetFrame(f32 frame) { m_Frame = frame; }
    bool IsEnabled() const { return m_IsEnabled; }
    const ResAnimationBlock* GetResource() const { return m_pRes; }

    util::IntrusiveListNode m_Link;

protected:
    const ResAnimationBlock* m_pRes;
    f32 m_Frame;
    bool m_IsEnabled;
};

class AnimTransformBasic : public AnimTransform {
public:
    NN_RUNTIME_TYPEINFO(AnimTransform)

    AnimTransformBasic();
    ~AnimTransformBasic() override;

    void Animate() override;
    void AnimatePane(Pane* pane) override;
    void AnimateMaterial(Material* material) override;
    void SetResource(gfx::Device* device, ResourceAccessor* accessor,
                     const ResAnimationBlock* block) override;
    void SetResource(gfx::Device* device, ResourceAccessor* accessor,
                     const ResAnimationBlock* block, u16 count) override;
    void BindPane(Pane* pane, bool recursive) override;
    void BindGroup(Group* group) override;
    void BindMaterial(Material* material) override;
    void ForceBindPane(Pane* pane, const Pane* source) override;
    void UnbindPane(const Pane* pane) override;
    void UnbindGroup(const Group* group) override;
    void UnbindMaterial(const Material* material) override;
    void UnbindAll() override;

protected:
    virtual void AnimatePaneImpl(Pane* pane, const ResAnimationContent* content);
    virtual void AnimateMaterialImpl(Material* material, const ResAnimationContent* content);
    virtual void AnimateExtUserDataImpl(ResExtUserData* data, const ResAnimationContent* content);

    void** m_pTexAry;
    void* m_pBindPairAry;
    u32 _38;
};
static_assert(sizeof(AnimTransformBasic) == 0x40);

}  // namespace nn::ui2d
