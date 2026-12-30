#pragma once

#include <container/seadOffsetList.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <math/seadBoundBox.h>
#include <math/seadVector.h>
#include <nn/util/util_IntrusiveList.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <prim/seadStringBuilder.h>
#include <xlink2/xlink2Event.h>
#include "eui/euiAnimButton.h"
#include "eui/euiAnimator.h"
#include "eui/euiBoxCursorNode.h"
#include "eui/euiButtonBase.h"
#include "eui/euiControlBase.h"
#include "eui/euiDrawInfoEx.h"
#include "eui/euiDrawTarget.h"
#include "eui/euiEffectLinkUser.h"
#include "eui/euiLayoutEx.h"
#include "eui/euiLinkUser.h"
#include "eui/euiSoundLink2User.h"
#include "eui/euiUtil.h"

namespace agl::utl {
class MultiFilter;
}

namespace nn::ui2d {
struct BuildArgSet;
class Pane;
class ResourceAccessor;
}  // namespace nn::ui2d

namespace xlink2 {
class SystemELink;
class UserInstanceSLink;
}  // namespace xlink2

namespace eui {

class AnimButton;
class ButtonGroup;
class LayoutEx;
class PartsEx;
class ScreenMgr;
class TagProcessor;
class TextBoxEx;
class UIController;

/// A layout with its controls.
class Screen : public sead::IDisposer, public sead::hostio::Node {
    SEAD_RTTI_BASE(Screen)
public:
    enum OpenOption {
        OpenOption_1 = 1,
        OpenOption_2 = 2,
        OpenOption_3 = 3,
        OpenOption_4 = 4,
    };

    enum CloseOption {
        CloseOption_1 = -1,
        CloseOption_2 = -2,
        CloseOption_3 = -3,
        CloseOption_4 = -4,
    };

    enum State : u8 {
        State_Closed = 0,
        State_Opening = 1,
        State_Opened = 2,
        State_Closing = 3,
    };

    enum Flag : u8 {
        /// The heap was created for the screen.
        Flag_OwnsHeap = 1 << 0,
        /// The layout has to be finalized along with the screen.
        Flag_OwnsLayout = 1 << 1,
        /// The screen is updated after the others.
        Flag_HasBoxCursor = 1 << 2,
        Flag_LayoutFinalized = 1 << 3,
        /// The textures of capture panes only exist while the screen is open.
        Flag_FreesCapture = 1 << 4,
        Flag_HasAlignPane = 1 << 5,
    };

    Screen();
    ~Screen() override;

    virtual bool isEnableControl() const;
    virtual void open(OpenOption option);
    virtual void close(CloseOption option);
    virtual void adjstBoxCursor(sead::BoundBox2f* bound, const BoxCursorNode* node) const;
    virtual BoxCursorNode* createBoxCursorNode(sead::Heap* heap);
    virtual void initialize(ScreenMgr* mgr, sead::Heap* heap, const char* name, s32 id,
                            s8 draw_unit_id, bool is_touch_device);
    virtual void update();
    virtual void draw(const DrawInfoEx::RenderBufferInfo* info);
    virtual const char* replacePartsLayoutName(const char* name, PartsEx* parts, LayoutEx* layout);
    virtual void afterBuildPane(nn::ui2d::Pane* pane, LayoutEx* layout,
                                const nn::ui2d::BuildArgSet& arg);
    virtual void beforeInitializeTextBox(TextBoxEx* text_box, LayoutEx* layout,
                                         const nn::ui2d::BuildArgSet& arg);

    bool isOpened() const;
    bool isOpening() const;
    bool isClosing() const;
    bool isClosed() const;
    s32 getViewerType() const;
    DrawTarget getDrawTarget() const;
    f32 getOpenFrameSize() const;
    void stopOpenAtFrame(f32 frame);
    void setOwnInitializeHeap(bool on);

    void setAnimatorActive(Animator* animator);
    void eraseAnimatorFromActiveList(Animator* animator);
    void eraseBoxCursorNodeFromRouteNodes(const BoxCursorNode* node);
    bool moveBoxCursorByButton(const AnimButton* button);
    void buttonStateChangeCallback(AnimButton* button, ButtonBase::State old_state,
                                   ButtonBase::State state);

    ScreenMgr* getScreenMgr() const { return mScreenMgr; }
    LayoutEx* getLayout() const { return mLayout; }
    ButtonGroup* getButtonGroup() const { return mButtonGroup; }
    ControlList& getControls() { return mControls; }
    sead::Heap* getHeap() const { return mHeap; }
    const sead::SafeString& getName() const { return mName; }
    bool isTouchDevice() const { return mIsTouchDevice; }
    s8 getDrawUnitId() const { return mDrawUnitId; }
    void setHasAlignPane() { mFlags.set(Flag_HasAlignPane); }
    void setButtonOnSoundEnabled(bool enabled) { mIsButtonOnSoundEnabled = enabled; }

protected:
    /// A filter that is used by several panes.
    struct MultiFilterEntry {
        static constexpr size_t getListNodeOffset() { return 0; }

        /* 0x00 */ sead::ListNode list_node;
        /* 0x10 */ agl::utl::MultiFilter* filter;
        /* 0x18 */ sead::SafeString name;
    };

    friend class BoxCursorControl;
    friend class BoxCursorMgr;
    friend class BoxCursorNode;
    friend class LayoutEx;
    friend class ScreenMgr;

    virtual const char* getLayoutName_() const;
    virtual const char* getMessageName_() const;
    virtual const char* getArchiveName_() const;
    /// @return whether the parts layouts are also opened and closed.
    virtual bool isPlayPartsInOut_() const;
    virtual bool isDisallowHitLowerScreenOnButtonHit_() const;
    virtual LayoutEx* doCreateLayout_(sead::Heap* heap);
    virtual DrawInfoEx* doCreateDrawInfoEx_(sead::Heap* heap);
    virtual ButtonGroup* doCreateButtonGroup_(sead::Heap* heap);
    virtual void doAfterBuildLayout_(sead::Heap* heap);
    virtual void doSetupDrawInfo_();
    virtual UIController* doCreateUIController_(sead::Heap* heap);
    virtual nn::ui2d::ResourceAccessor* doCreateResourceAccessor_(sead::Heap* heap);
    virtual TagProcessor* doCreateTagProcessor_(sead::Heap* heap);
    virtual void doBuildLayout_(const sead::SafeString& name, nn::ui2d::ResourceAccessor* accessor);
    virtual void doLoadResource_(sead::Heap* heap);
    virtual void doInitialize_(sead::Heap* heap);
    virtual void doUpdate_();
    virtual f32 getAnimationStep_() const;
    virtual void doDraw_(const DrawInfoEx::RenderBufferInfo* info);
    virtual void doOpenStart_();
    virtual void doOpenEnd_();
    virtual void doCloseStart_();
    virtual void doCloseEnd_();
    virtual void doButtonOnStart_(AnimButton* button);
    virtual void doButtonOnEnd_(AnimButton* button);
    virtual void doButtonOffStart_(AnimButton* button);
    virtual void doButtonOffEnd_(AnimButton* button);
    virtual void doButtonDownStart_(AnimButton* button);
    virtual void doButtonDownEnd_(AnimButton* button);
    virtual void doButtonCancelStart_(AnimButton* button);
    virtual void doButtonCancelEnd_(AnimButton* button);
    virtual xlink2::SystemELink* getElinkSystem_() const;
    virtual void* getSlink2ResourceList_(xlink2::UserInstanceSLink* user) const;
    virtual s32 getSlink2LocalPropertyNum_() const;
    virtual void setSlink2PropertyDefinition_(xlink2::UserInstanceSLink* user);
    virtual void updateButton_();
    virtual void updateControl_();
    virtual void openStart_(OpenOption option);
    virtual bool isOpenEnd_();
    virtual void openEnd_();
    virtual void closeStart_(CloseOption option);
    virtual bool isCloseEnd_();
    virtual void closeEnd_();
    virtual bool isForceGlbMtxDirty_() const;
    virtual void updateAnimator_();
    virtual void registerController_();
    virtual void unregisterController_();
    virtual void setupPaneAfterBuild_(nn::ui2d::Pane* pane, LayoutEx* layout, u32* num_effects);
    virtual void countEffectLinkPane_(nn::ui2d::Pane* pane, u32* num_effects) {
        if (pane->FindExtUserDataByName("EffectLinkOn"))
            ++*num_effects;
    }
    virtual void createEffectLinkUser_(sead::Heap* heap, u32 num_effects) {
        if (num_effects == 0)
            return;
        auto* user = new (heap) EffectLinkUser;
        user->initialize(heap, num_effects, mLayout, mName.cstr());
        mELinkUser = user;
    }
    virtual void createSoundLink2User_(sead::Heap* heap);
    virtual void invokeSoundLink2Event_(const char* name) {
        static_cast<SoundLink2User*>(mSLinkUser)->searchAndEmit(name);
    }
    virtual void invokeSoundLink2ButtonEvent_(AnimButton* button, const char* name) {
        sead::FixedStringBuilder<256> event_name;
        const bool is_parts_button = button->GetFlags().isOn(ButtonBase::Flag_IsPartsButton);
        const char* button_name = button->GetName();
        const auto* layout = button->GetLayout();
        if (is_parts_button)
            layout = layout->getParentLayout();
        CreateLayoutItemUniqueName(&event_name, button_name, layout);
        event_name.append(name, -1);

        auto handle = static_cast<SoundLink2User*>(mSLinkUser)->searchAndEmit(event_name.cstr());
        auto* event = handle.getEvent();
        if (event && event->getCreateId() == handle.getCreateId())
            return;

        // The button does not have its own sound.
        event_name.copy("button", -1);
        event_name.append(name, -1);
        static_cast<SoundLink2User*>(mSLinkUser)->searchAndEmit(event_name.cstr());
    }

public:
    virtual void invokeSoundLink2AnimPlayEvent(Animator* animator, const char* name) {
        sead::FixedStringBuilder<256> event_name;
        event_name.copy("anim_", -1);
        AppendLayoutItemUniqueName(&event_name, animator->GetTagName(), animator->GetLayout());
        event_name.append(name, -1);
        static_cast<SoundLink2User*>(mSLinkUser)->searchAndEmit(event_name.cstr());
    }

    void invokeSoundLink2Event(const char* name) { invokeSoundLink2Event_(name); }

protected:
    using AnimatorList = nn::util::IntrusiveList<
        Animator, nn::util::IntrusiveListMemberNodeTraits<Animator, &Animator::mActiveLink>>;

    static void setPropertyDefinitionCallbackStatic_(void* screen, xlink2::UserInstanceSLink* user);

    void setDrawUnitId_(s8 draw_unit_id);
    void requestCapture_();
    bool isAllowedHit_() const;
    nn::ui2d::Pane* findPane_(const char* name);
    LayoutEx* findPartsLayout_(const char* name);
    ControlBase* findControlWithParentParts_(const char* name, const char* parts_name);
    ControlBase* findControlWithParentLayout_(const char* name, const LayoutEx* layout);
    ControlBase* findControlWithParts_(const char* name, const char* parts_name);
    ControlBase* findControlWithLayout_(const char* name, const LayoutEx* layout);
    void iteratePaneForSetupPaneAfterBuild_(nn::ui2d::Pane* pane, LayoutEx* layout,
                                            u32* num_effects);
    void iteratePaneForAdjustPaneSizeToTextSize_(nn::ui2d::Pane* pane, LayoutEx* layout);
    void adjustPaneSizeToTextSizeAll_(LayoutEx* layout);
    void createRestAnimators_();
    void muteNextNoOperationButtonOnSE_();

    BoxCursorNode* findBoxCursorNodeByButton_(const AnimButton* button);
    BoxCursorNode* findBoxCursorNodeByTag_(s32 tag);
    void setPrimaryBoxCursorNode_(BoxCursorNode* node);
    void setPrimaryBoxCursorNodeByTag_(s32 tag);
    void setPrimaryBoxCursorNodeByButton_(const AnimButton* button);
    void moveBoxCursor_(BoxCursorNode* node);
    void moveBoxCursorByTag_(s32 tag);
    void moveBoxCursorByButton_(const AnimButton* button);

    /* 0x028 */ ScreenMgr* mScreenMgr = nullptr;
    /* 0x030 */ LayoutEx* mLayout = nullptr;
    /* 0x038 */ ButtonGroup* mButtonGroup = nullptr;
    /* 0x040 */ ControlList mControls;
    /* 0x050 */ ControlList mLetterControls;
    /* 0x060 */ UIController* mUIController = nullptr;
    /* 0x068 */ DrawInfoEx* mDrawInfo = nullptr;
    /* 0x070 */ TagProcessor* mTagProcessor = nullptr;
    /* 0x078 */ AnimatorList mActiveAnimators;
    /* 0x088 */ sead::OffsetList<BoxCursorNode> mBoxCursorNodes;
    /* 0x0a0 */ sead::OffsetList<MultiFilterEntry> mMultiFilters;
    /* 0x0b8 */ sead::Heap* mHeap = nullptr;
    /* 0x0c0 */ s32 mId = -1;
    /* 0x0c8 */ sead::SafeString mName;
    /* 0x0d8 */ BoxCursorNode* mPrimaryBoxCursorNode = nullptr;
    /* 0x0e0 */ const BoxCursorNode* mLastBoxCursorNode = nullptr;
    /* 0x0e8 */ IELinkUser* mELinkUser = nullptr;
    /* 0x0f0 */ ISLinkUser* mSLinkUser = nullptr;
    /// The box cursor only moves to nodes that are within this angle of the direction.
    /* 0x0f8 */ f32 mBoxCursorSearchAngle = sead::Mathf::pi() / 4;
    /* 0x0fc */ s8 mDrawUnitId = -1;
    /// An open option or a close option. 0 if there is no request.
    /* 0x0fd */ s8 mRequest = 0;
    /* 0x0fe */ u8 mState = State_Closed;
    /* 0x0ff */ u8 mCloseState = 0;
    /* 0x100 */ bool mIsInitialized = false;
    /* 0x101 */ bool mIsUpdated = false;
    /* 0x102 */ bool mIsHidden = false;
    /* 0x103 */ bool mIsPaused = false;
    /* 0x104 */ bool mIsTouchDevice = false;
    /* 0x105 */ bool mIsCaptureRequested = false;
    /* 0x106 */ bool mIsButtonOnSoundEnabled = true;
    /* 0x107 */ sead::BitFlag8 mFlags = 3;
};
static_assert(sizeof(Screen) == 0x108);

}  // namespace eui
