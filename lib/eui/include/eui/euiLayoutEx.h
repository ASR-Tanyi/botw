#pragma once

#include <nn/ui2d/ui2d_Layout.h>
#include <nn/ui2d/ui2d_Pane.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include "eui/euiDrawTarget.h"

namespace nn::ui2d {
class Group;
struct ResTextBox;
}  // namespace nn::ui2d

namespace eui {

class Animator;
class AnimatorSet;
class MessageString;
class Screen;

class LayoutEx : public nn::ui2d::Layout {
public:
    NN_RUNTIME_TYPEINFO(nn::ui2d::Layout)

    enum OpenAnim {
        OpenAnim_Play = 0,
        OpenAnim_Skip = 1,
        OpenAnim_2 = 2,
    };

    enum Flag : u8 {
        /// The size of some panes depends on the size of texts.
        Flag_AdjustPaneSizeToText = 1 << 0,
        /// The loop animation starts at a random frame.
        Flag_LoopRandom = 1 << 1,
    };

    enum AnimState : u8 {
        AnimState_Closed = 0,
        AnimState_Opening = 1,
        AnimState_Opened = 2,
        AnimState_Closing = 3,
    };

    explicit LayoutEx(Screen* screen);
    LayoutEx(const LayoutEx& other, const char* name, LayoutEx* parent);
    ~LayoutEx() override = default;

    virtual void animatorDisableCallback(Animator* animator);

    Animator* createAnimatorAuto(const char* tag_name, bool enabled);
    Animator* tryCreateAnimatorAuto(const char* tag_name, bool enabled);
    Animator* tryCreateAnimatorAutoWithWarning(const char* tag_name, bool enabled);
    AnimatorSet* createAnimatorSet(const char* const* tag_names, u32 num, bool enabled);
    const void* GetAnimResourceData(const char* tag_name);
    Animator* createAnimatorWithGroup(const char* tag_name, nn::ui2d::Group* group, bool enabled);
    Animator* createUnbindedAnimator(const char* tag_name, bool enabled);
    Animator* createUnbindedAnimatorWithAnimNumMultiple(const char* tag_name, s32 num,
                                                        bool enabled);
    Animator* findAnimator(const char* tag_name);

    /// @return the number of text boxes whose text was changed.
    s32 setMessageStringForEachId(const char* id, const MessageString& message,
                                  bool adjust_pane_size, void* user_data);
    s32 setMessageStringForEachIdWithPage(const char* id, const MessageString& message,
                                          bool* has_page, u32 page, bool adjust_pane_size,
                                          void* user_data);

    LayoutEx* findPartsLayout(const char* name);
    void startAnimOpenImpl_(bool parts, OpenAnim anim, bool a3);
    void startAnimCloseImpl_(bool parts, bool skip);
    void disableLoopAnimator_(bool parts);
    bool isAnimOpenEnd(bool parts) const;
    bool isAnimCloseEnd(bool parts) const;
    void setDrawTargetAnim(DrawTarget target);

    /// Updates the matrices of the panes.
    void calculate(nn::ui2d::DrawInfo& draw_info, bool force_dirty) {
        CalculateImpl(draw_info, force_dirty);
    }

    Screen* getScreen() const { return mScreen; }
    Animator* getOpenAnimator() const { return mOpenAnimator; }
    Animator* getCloseAnimator() const { return mCloseAnimator; }
    Animator* getLoopAnimator() const { return mLoopAnimator; }
    void setOpenAnimator(Animator* animator) { mOpenAnimator = animator; }
    void setCloseAnimator(Animator* animator) { mCloseAnimator = animator; }
    LayoutEx* getParentLayout() const { return mParentLayout; }
    void setAdjustPaneSizeToText() { mFlags.set(Flag_AdjustPaneSizeToText); }
    AnimState getAnimState() const { return mAnimState; }
    /// @return whether this is the layout of a parts pane.
    bool isPartsLayout() const { return GetRootPane()->GetParent() != nullptr; }
    /// @return the name of the parts pane if this is the layout of a parts pane.
    const char* getUniqueName() const {
        return GetRootPane()->GetParent() ? GetRootPane()->GetName() : GetName();
    }

protected:
    bool BuildImpl(nn::ui2d::BuildResultInformation* info, nn::gfx::Device* device,
                   const void* resource, nn::ui2d::ResourceAccessor* accessor,
                   const nn::ui2d::BuildArgSet& arg, const PartsBuildDataSet* parts_data) override;
    nn::ui2d::Pane* BuildPaneObj(nn::ui2d::BuildResultInformation* info, nn::gfx::Device* device,
                                 u32 kind, const void* block, const void* override_block,
                                 const nn::ui2d::BuildArgSet& arg) override;
    nn::ui2d::Layout* BuildPartsLayout(nn::ui2d::BuildResultInformation* info,
                                       nn::gfx::Device* device, const char* name,
                                       const PartsBuildDataSet& parts_data,
                                       const nn::ui2d::BuildArgSet& arg) override;
    void CalculateImpl(nn::ui2d::DrawInfo& draw_info, bool force_dirty) override;

    virtual LayoutEx* doCreatePartsLayout_(const char* name, const PartsBuildDataSet& parts_data,
                                           const nn::ui2d::BuildArgSet& arg);
    /// @return whether the archive exists.
    virtual bool attachPartsLayoutArchive_(const sead::SafeString& name);
    virtual void doInitializeDefalutAnimator_();
    virtual nn::ui2d::Pane* buildPaneObjImpl_(nn::ui2d::BuildResultInformation* info, u32 kind,
                                              const void* block, const void* override_block,
                                              const nn::ui2d::BuildArgSet& arg);
    virtual void afterBuildPane_(nn::ui2d::Pane* pane, const nn::ui2d::BuildArgSet& arg);

    s32 setMessageStringForEachIdRecursive_(nn::ui2d::Pane* pane, const char* id,
                                            const MessageString& message, bool* has_page, s32 page,
                                            void* user_data);
    void adjustPaneSizeToTextSizeRecursive_(nn::ui2d::Pane* pane);
    bool isScalableFontTextBox_(const nn::ui2d::ResTextBox* block,
                                const nn::ui2d::ResTextBox* override_block,
                                const nn::ui2d::BuildArgSet& arg);
    void invokeSoundLink2AnimEvent_(const char* suffix);

private:
    friend class Screen;

    /* 0x60 */ Animator* mOpenAnimator = nullptr;
    /* 0x68 */ Animator* mCloseAnimator = nullptr;
    /* 0x70 */ Animator* mLoopAnimator = nullptr;
    /* 0x78 */ Animator* mDrawTargetAnimator = nullptr;
    /* 0x80 */ Screen* mScreen;
    /* 0x88 */ LayoutEx* mParentLayout = nullptr;
    /* 0x90 */ sead::BitFlag8 mFlags = 0;
    /* 0x91 */ AnimState mAnimState = AnimState_Opened;
};
static_assert(sizeof(LayoutEx) == 0x98);

}  // namespace eui
