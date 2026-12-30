#include "eui/euiScreen.h"
#include <controller/seadControllerMgr.h>
#include <gfx/seadDrawContext.h>
#include <gfx/seadGraphics.h>
#include <nn/ui2d/ui2d_DynamicCast.h>
#include <xlink2/xlink2UserInstanceSLink.h>
#include "eui/euiAnimButton.h"
#include "eui/euiArcResourceMgr.h"
#include "eui/euiBoxCursorMgr.h"
#include "eui/euiButtonGroup.h"
#include "eui/euiCheckKeepButton.h"
#include "eui/euiConstantBuffer.h"
#include "eui/euiControlCreator.h"
#include "eui/euiHoverButton.h"
#include "eui/euiLayoutEx.h"
#include "eui/euiMessageMgr.h"
#include "eui/euiMultiArcResourceAccessor.h"
#include "eui/euiPartsEx.h"
#include "eui/euiScreenMgr.h"
#include "eui/euiSoundLink2User.h"
#include "eui/euiTagProcessor.h"
#include "eui/euiTapButton.h"
#include "eui/euiTextBoxEx.h"
#include "eui/euiTextSearcher.h"
#include "eui/euiUIController.h"
#include "eui/euiUniteButton.h"
#include "eui/euiUtil.h"
#include "utility/aglMultiFilter.h"

namespace eui {

Screen::Screen() {
    mBoxCursorNodes.initOffset(BoxCursorNode::getListNodeOffset());
    mMultiFilters.initOffset(MultiFilterEntry::getListNodeOffset());
}

Screen::~Screen() {
    if (mId != -1)
        mScreenMgr->resetScreenId(mId);

    if (auto* box_cursor_mgr = mScreenMgr->getBoxCursorMgr()) {
        for (auto& node : mBoxCursorNodes)
            box_cursor_mgr->eraseNodeLinks(&node);
    }

    for (auto& control : mControls)
        control.~ControlBase();
    for (auto& control : mLetterControls)
        control.~ControlBase();

    if (mELinkUser)
        mELinkUser->destroy();
    if (mSLinkUser)
        mSLinkUser->destroy();

    if (mLayout && !mFlags.isOn(Flag_OwnsLayout) && mFlags.isOn(Flag_FreesCapture) && !isClosed())
        IteratePaneForFreeCapture(mLayout->GetRootPane(), mLayout);

    for (auto& entry : mMultiFilters) {
        delete entry.filter;
        entry.filter = nullptr;
    }

    if (mLayout) {
        auto* accessor = mLayout->GetResourceAccessor();

        if (mFlags.isOn(Flag_OwnsLayout) && !mFlags.isOn(Flag_LayoutFinalized)) {
            NwAllocator::initialize(mHeap);
            mLayout->Finalize(GetGfxDevice());
            delete mLayout;
            NwAllocator::finalize();
            mLayout = nullptr;
        }

        if (accessor) {
            accessor->UnregisterTextureViewFromDescriptorPool(UnregisterSlotForTexture, nullptr);
            NwAllocator::initialize(mHeap);
            if (nn::font::IsDerivedFrom<MultiArcResourceAccessor>(accessor))
                accessor->Finalize(GetGfxDevice());
            NwAllocator::finalize();
        }
    }
}

bool Screen::isClosed() const {
    return mState == State::Closed && mRequest <= 0;
}

void Screen::initialize(ScreenMgr* mgr, sead::Heap* heap, const char* name, s32 id, s8 draw_unit_id,
                        bool is_touch_device) {
    mScreenMgr = mgr;
    mHeap = heap;
    mId = id;
    mDrawUnitId = draw_unit_id;
    mName = name;
    mIsInitialized = true;
    mIsTouchDevice = is_touch_device;

    mDrawInfo = doCreateDrawInfoEx_(heap);
    mButtonGroup = doCreateButtonGroup_(heap);
    mButtonGroup->SetTouchDevice(is_touch_device);

    NwAllocator::initialize(heap);
    mLayout = doCreateLayout_(heap);
    if (isEnableControl())
        mUIController = doCreateUIController_(heap);
    auto* accessor = doCreateResourceAccessor_(heap);
    mTagProcessor = doCreateTagProcessor_(heap);

    sead::Graphics::instance()->lockDrawContext();
    {
        sead::FixedSafeString<72> layout_name;
        layout_name.format("%s.bflyt", getLayoutName_());
        doBuildLayout_(layout_name, accessor);
    }
    accessor->RegisterTextureViewToDescriptorPool(RegisterSlotForTexture, nullptr);
    doAfterBuildLayout_(heap);
    sead::Graphics::instance()->unlockDrawContext();

    u32 num_effects = 0;
    iteratePaneForSetupPaneAfterBuild_(mLayout->GetRootPane(), mLayout, &num_effects);
    createSoundLink2User_(heap);

    const f32 step = getAnimationStep_();
    for (auto& control : mLetterControls)
        control.Update(step);

    doSetupDrawInfo_();
    doLoadResource_(heap);
    sead::Graphics::instance()->lockDrawContext();
    doInitialize_(heap);
    sead::Graphics::instance()->unlockDrawContext();
    createEffectLinkUser_(heap, num_effects);

    // Textures that were acquired in the meantime have to be registered too.
    accessor->RegisterTextureViewToDescriptorPool(RegisterSlotForTexture, nullptr);
    NwAllocator::finalize();
}

void Screen::iteratePaneForSetupPaneAfterBuild_(nn::ui2d::Pane* pane, LayoutEx* layout,
                                                u32* num_effects) {
    if (auto* parts = nn::ui2d::DynamicCast<PartsEx*>(pane))
        layout = static_cast<LayoutEx*>(parts->GetLayout());
    setupPaneAfterBuild_(pane, layout, num_effects);
    for (auto& child : pane->GetChildList())
        iteratePaneForSetupPaneAfterBuild_(&child, layout, num_effects);
}

void Screen::open(OpenOption option) {
    if (mRequest <= option)
        mRequest = option;
    mScreenMgr->activateScreen(mId);
}

void Screen::close(CloseOption option) {
    if (mRequest >= option)
        mRequest = option;
    if (mState == State::Closed)
        mScreenMgr->inactivateScreen(mId);
}

bool Screen::isOpened() const {
    return mState == State::Opened && mRequest >= 0;
}

bool Screen::isOpening() const {
    if (mState == State::Opening)
        return true;
    if (mRequest < 1)
        return false;
    return mState == State::Closed || mState == State::Closing;
}

bool Screen::isClosing() const {
    if (mState == State::Closing)
        return true;
    if (mRequest >= 0)
        return false;
    return mState == State::Opening || mState == State::Opened;
}

s32 Screen::getViewerType() const {
    return 0;
}

void Screen::adjstBoxCursor(sead::BoundBox2f* bound, const BoxCursorNode* node) const {}

BoxCursorNode* Screen::createBoxCursorNode(sead::Heap* heap) {
    return new (heap) BoxCursorNode;
}

void Screen::setAnimatorActive(Animator* animator) {
    mActiveAnimators.push_back(*animator);
}

void Screen::eraseAnimatorFromActiveList(Animator* animator) {
    mActiveAnimators.erase(mActiveAnimators.iterator_to(*animator));
}

void Screen::setOwnInitializeHeap(bool on) {
    mFlags.change(Flag_OwnsHeap, on);
}

void Screen::eraseBoxCursorNodeFromRouteNodes(const BoxCursorNode* node) {
    for (auto& other : mBoxCursorNodes)
        other.eraseNodeFromRouteNodes(node);
}

bool Screen::moveBoxCursorByButton(const AnimButton* button) {
    auto* box_cursor_mgr = mScreenMgr->getBoxCursorMgr();
    if (box_cursor_mgr && box_cursor_mgr->isEnabled(getDrawTarget())) {
        if (auto* node = findBoxCursorNodeByButton_(button)) {
            box_cursor_mgr->moveBoxCursor(node);
            return true;
        }
    }
    return false;
}

DrawTarget Screen::getDrawTarget() const {
    return mScreenMgr->getDrawTarget(mDrawUnitId);
}

BoxCursorNode* Screen::findBoxCursorNodeByButton_(const AnimButton* button) {
    for (auto& node : mBoxCursorNodes) {
        if (node.getButton() == button)
            return &node;
    }
    return nullptr;
}

void Screen::afterBuildPane(nn::ui2d::Pane* pane, LayoutEx* layout,
                            const nn::ui2d::BuildArgSet& arg) {}

void Screen::beforeInitializeTextBox(TextBoxEx* text_box, LayoutEx* layout,
                                     const nn::ui2d::BuildArgSet& arg) {}

void Screen::update() {
    const s32 open_option = mRequest;
    const bool is_paused = mIsPaused;

    if (open_option > 0) {
        mRequest = 0;
        const bool is_closed = mState == State::Closed || mState == State::Closing;
        if (is_closed || open_option == OpenOption_2) {
            openStart_(OpenOption(open_option));
            if (open_option == OpenOption_4)
                openEnd_();
        } else if (open_option == OpenOption_3 && mState == State::Opening) {
            mLayout->startAnimOpenImpl_(isPlayPartsInOut_(), LayoutEx::OpenAnim_Skip, true);
        }
    }

    if (mState == State::Opening && isOpenEnd_())
        openEnd_();

    if (!is_paused) {
        doUpdate_();
        updateButton_();
    }

    if (mButtonGroup->GetHitButton() && isDisallowHitLowerScreenOnButtonHit_())
        mScreenMgr->disallowHit(mDrawUnitId);

    if (!is_paused)
        updateControl_();

    const s32 close_option = mRequest;
    if (close_option < 0) {
        mRequest = 0;
        if (mState == State::Opening || mState == State::Opened)
            closeStart_(CloseOption(close_option));
        else if (close_option == CloseOption_4 && mState == State::Closing)
            mLayout->startAnimCloseImpl_(isPlayPartsInOut_(), true);
    }

    if (mState == State::Closing && isCloseEnd_() && mCloseState != 2) {
        if (mCloseState == 0 && mRequest <= 0)
            mScreenMgr->inactivateScreen(mId);
        closeEnd_();
    }

    if (mELinkUser)
        mELinkUser->preCalc();

    if (!is_paused)
        updateAnimator_();

    if (mIsCaptureRequested && mFlags.isOn(Flag_FreesCapture)) {
        IteratePaneForRequestCapture(mLayout->GetRootPane());
        mIsCaptureRequested = false;
    }

    // All matrices have to be calculated once.
    if (!mIsUpdated) {
        mDrawInfo->SetInvisiblePaneCalculateMtx(true);
        mDrawInfo->SetAlphaZeroPaneCalculateMtx(true);
    }
    mLayout->calculate(*mDrawInfo, isForceGlbMtxDirty_());
    if (!mIsUpdated) {
        mDrawInfo->SetInvisiblePaneCalculateMtx(false);
        mDrawInfo->SetAlphaZeroPaneCalculateMtx(false);
        mIsUpdated = true;
    }

    if (mELinkUser)
        mELinkUser->calc();
    if (mSLinkUser)
        mSLinkUser->calc();
}

f32 Screen::getOpenFrameSize() const {
    if (!mLayout->mOpenAnimator)
        return 0.0f;
    return mLayout->mOpenAnimator->GetFrameSize();
}

void Screen::stopOpenAtFrame(f32 frame) {
    if (mLayout->mOpenAnimator)
        mLayout->mOpenAnimator->Stop(frame);
}

void Screen::doUpdate_() {}

void Screen::updateButton_() {
    if (!isEnableControl())
        return;

    if (mUIController->isPointerOn() && isAllowedHit_()) {
        const auto rect = mLayout->GetLayoutRect();
        const auto& pointer = mUIController->getPointer();
        f32 x, y;
        if (mIsTouchDevice) {
            x = pointer.x / 854.0f * 1280.0f + rect.GetWidth() * -0.5f;
            y = pointer.y / 480.0f * -720.0f;
        } else {
            x = pointer.x + rect.GetWidth() * -0.5f;
            y = -pointer.y;
        }
        y += rect.GetHeight() * -0.5f;
        const sead::Vector2f pos(x, y);
        mButtonGroup->Update(&pos, mUIController->isTouchTrig(), mUIController->isTouchRelease(),
                             mUIController->isTouchRepeat());
    } else {
        mButtonGroup->Update(nullptr, false, mUIController->isTouchRelease(), false);
    }
}

bool Screen::isAllowedHit_() const {
    return mScreenMgr->isHitAllowed(mDrawUnitId);
}

void Screen::buttonStateChangeCallback(AnimButton* button, ButtonBase::State old_state,
                                       ButtonBase::State state) {
    switch (old_state) {
    case ButtonBase::State_On:
        doButtonOnEnd_(button);
        break;
    case ButtonBase::State_Off:
        doButtonOffEnd_(button);
        break;
    case ButtonBase::State_Down:
        doButtonDownEnd_(button);
        break;
    case ButtonBase::State_Cancel:
        doButtonCancelEnd_(button);
        break;
    default:
        break;
    }

    switch (state) {
    case ButtonBase::State_On:
        doButtonOnStart_(button);
        if (!mSLinkUser)
            break;
        if (!mIsButtonOnSoundEnabled)
            mIsButtonOnSoundEnabled = true;
        else if (!button->IsDowning())
            invokeSoundLink2ButtonEvent_(button, "_on");
        break;
    case ButtonBase::State_Off:
        doButtonOffStart_(button);
        break;
    case ButtonBase::State_Down: {
        doButtonDownStart_(button);
        if (!mSLinkUser)
            break;

        mSLinkUser->setButtonProperty(button->GetButtonProperty());
        if (button->IsPlayDisableAnim()) {
            invokeSoundLink2ButtonEvent_(button, "_noeffect");
            break;
        }

        bool is_check_sound = false;
        if (nn::ui2d::DynamicCast<CheckKeepButton*>(button)) {
            invokeSoundLink2ButtonEvent_(button, "_check");
            is_check_sound = true;
        } else if (auto* check_button = nn::ui2d::DynamicCast<CheckButton*>(button)) {
            if (check_button->IsCheckEnabled()) {
                if (check_button->IsChecked())
                    invokeSoundLink2ButtonEvent_(button, "_check");
                else
                    invokeSoundLink2ButtonEvent_(button, "_uncheck");
                is_check_sound = true;
            }
        }

        if (auto* unite_button = nn::ui2d::DynamicCast<UniteButton*>(button)) {
            switch (unite_button->GetButtonType()) {
            case UniteButton::ButtonType::CheckKeepButton:
                if (!unite_button->IsChecked()) {
                    invokeSoundLink2ButtonEvent_(button, "_check");
                    return;
                }
                break;
            case UniteButton::ButtonType::CheckButton:
                if (unite_button->IsChecked())
                    invokeSoundLink2ButtonEvent_(button, "_check");
                else
                    invokeSoundLink2ButtonEvent_(button, "_uncheck");
                return;
            default:
                break;
            }
        }

        if (!is_check_sound)
            invokeSoundLink2ButtonEvent_(button, "_decide");
        break;
    }
    case ButtonBase::State_Cancel:
        doButtonCancelStart_(button);
        break;
    default:
        break;
    }
}

void Screen::updateControl_() {
    const f32 step = getAnimationStep_();
    for (auto& control : mControls)
        control.Update(step);
}

void Screen::updateAnimator_() {
    const f32 step = getAnimationStep_();
    for (auto it = mActiveAnimators.begin(), end = mActiveAnimators.end(); it != end;) {
        auto current = it;
        auto& animator = *it;
        ++it;

        animator.Animate();
        if (animator.IsPlaying() && animator.IsEnabled()) {
            animator.UpdateFrame(step);
        } else if (animator.mFlags.isOff(Animator::Flag_1)) {
            animator.Disable();
            animator.GetLayout()->animatorDisableCallback(&animator);
            const bool is_finished = animator.IsFinished();
            animator.mFlags.reset(Animator::cUpdateFlags);
            // The last frame still has to be applied to the panes.
            if (is_finished)
                animator.mFlags.set(Animator::Flag_1);
            else
                mActiveAnimators.erase(current);
        } else {
            mActiveAnimators.erase(current);
            animator.mFlags.reset(Animator::cUpdateFlags);
        }
    }
}

// NON_MATCHING: the number of controllers is compared as an unsigned number
void Screen::registerController_() {
    auto* mgr = sead::ControllerMgr::instance();
    if (!isEnableControl())
        return;

    if (mIsTouchDevice) {
        if (auto* controller = mgr->getController(1))
            mUIController->registerWith(controller, true);
    } else {
        mUIController->registerWith(sead::ControllerMgr::instance()->getController(0), true);
    }
}

void Screen::unregisterController_() {
    if (isEnableControl()) {
        mUIController->unregister();
        mUIController->setIdle();
    }
}

void Screen::setupPaneAfterBuild_(nn::ui2d::Pane* pane, LayoutEx* layout, u32* num_effects) {
    SetupPaneAfterBuild(pane, layout);
    HoverButton::CreateHoverButton(pane, layout, mButtonGroup);
    TapButton::CreateTapButton(pane, layout, mButtonGroup);
    if (auto* text_box = nn::ui2d::DynamicCast<TextBoxEx*>(pane))
        text_box->createLetterAnimControl_(&mControls, layout);
    countEffectLinkPane_(pane, num_effects);
}

void Screen::iteratePaneForAdjustPaneSizeToTextSize_(nn::ui2d::Pane* pane, LayoutEx* layout) {
    if (auto* parts = nn::ui2d::DynamicCast<PartsEx*>(pane))
        layout = static_cast<LayoutEx*>(parts->GetLayout());
    AdjustPaneSizeToTextSize(pane, layout);
    for (auto& child : pane->GetChildList())
        iteratePaneForAdjustPaneSizeToTextSize_(&child, layout);
}

void Screen::setPropertyDefinitionCallbackStatic_(void* screen, xlink2::UserInstanceSLink* user) {
    static_cast<Screen*>(screen)->setSlink2PropertyDefinition_(user);
}

void Screen::openStart_(OpenOption option) {
    if (mFlags.isOn(Flag_FreesCapture))
        IteratePaneForSetupPaneAfterBuild(mLayout->GetRootPane(), mLayout);

    switch (option) {
    case OpenOption_2:
        mLayout->startAnimCloseImpl_(isPlayPartsInOut_(), true);
        [[fallthrough]];
    case OpenOption_1:
        mLayout->startAnimOpenImpl_(isPlayPartsInOut_(), LayoutEx::OpenAnim_Play, true);
        break;
    case OpenOption_3:
        mLayout->startAnimOpenImpl_(isPlayPartsInOut_(), LayoutEx::OpenAnim_Skip, true);
        break;
    case OpenOption_4:
        mLayout->startAnimOpenImpl_(true, LayoutEx::OpenAnim_2, true);
        break;
    }

    if (mELinkUser)
        mELinkUser->activate();
    if (mSLinkUser) {
        mSLinkUser->activate();
        if (option == OpenOption_1 || option == OpenOption_2)
            invokeSoundLink2Event_("open");
    }

    mState = State::Opening;
    mCloseState = 0;
    mIsButtonOnSoundEnabled = false;
    doOpenStart_();
}

bool Screen::isOpenEnd_() {
    return mLayout->isAnimOpenEnd(isPlayPartsInOut_());
}

void Screen::openEnd_() {
    registerController_();
    mState = State::Opened;
    doOpenEnd_();
}

void Screen::closeStart_(CloseOption option) {
    if (mELinkUser)
        mELinkUser->deactivate();
    mCloseState = 0;

    switch (option) {
    case CloseOption_4:
        mLayout->startAnimCloseImpl_(isPlayPartsInOut_(), true);
        break;
    case CloseOption_3:
        mLayout->startAnimCloseImpl_(isPlayPartsInOut_(), false);
        return;
    case CloseOption_2:
        mCloseState = 1;
        mLayout->startAnimCloseImpl_(isPlayPartsInOut_(), false);
        break;
    case CloseOption_1:
        mLayout->startAnimCloseImpl_(isPlayPartsInOut_(), false);
        if (mSLinkUser)
            invokeSoundLink2Event_("close");
        break;
    }

    mState = State::Closing;
    unregisterController_();
    doCloseStart_();
}

bool Screen::isCloseEnd_() {
    return mLayout->isAnimCloseEnd(isPlayPartsInOut_());
}

void Screen::closeEnd_() {
    if (mSLinkUser)
        mSLinkUser->deactivate();

    switch (mCloseState) {
    case 0:
        mState = State::Closed;
        break;
    case 1:
        mCloseState = 2;
        break;
    }
    mRequest = 0;
    doCloseEnd_();

    if (mFlags.isOn(Flag_FreesCapture))
        IteratePaneForFreeCapture(mLayout->GetRootPane(), mLayout);
}

void Screen::draw(const DrawInfoEx::RenderBufferInfo* info) {
    doDraw_(info);
}

const char* Screen::replacePartsLayoutName(const char* name, PartsEx* parts, LayoutEx* layout) {
    return name;
}

bool Screen::isEnableControl() const {
    return false;
}

const char* Screen::getLayoutName_() const {
    return nullptr;
}

const char* Screen::getMessageName_() const {
    return getLayoutName_();
}

const char* Screen::getArchiveName_() const {
    return getLayoutName_();
}

bool Screen::isPlayPartsInOut_() const {
    return false;
}

bool Screen::isDisallowHitLowerScreenOnButtonHit_() const {
    return true;
}

LayoutEx* Screen::doCreateLayout_(sead::Heap* heap) {
    return new (heap) LayoutEx(this);
}

DrawInfoEx* Screen::doCreateDrawInfoEx_(sead::Heap* heap) {
    return new (heap, 0x10) DrawInfoEx;
}

ButtonGroup* Screen::doCreateButtonGroup_(sead::Heap* heap) {
    return new (heap) ButtonGroup;
}

void Screen::doAfterBuildLayout_(sead::Heap* heap) {}

void Screen::doSetupDrawInfo_() {
    mDrawInfo->SetGraphicsResource(mScreenMgr->getGraphicsResource());
    SetupDrawInfoOrtho(mDrawInfo, mLayout->GetLayoutSize());
    mScreenMgr->getConstantBuffer()->setToDrawInfo(mDrawInfo);
}

UIController* Screen::doCreateUIController_(sead::Heap* heap) {
    return new (heap) UIController;
}

nn::ui2d::ResourceAccessor* Screen::doCreateResourceAccessor_(sead::Heap* heap) {
    auto* arc_resource_mgr = mScreenMgr->getArcResourceMgr();
    auto* accessor =
        new (heap) MultiArcResourceAccessor(arc_resource_mgr, mScreenMgr->getFontMgr());
    auto* resource = arc_resource_mgr->findArcResource(getArchiveName_());
    if (!resource)
        return nullptr;
    accessor->attachArchive(resource->getData(), resource->getTextureFile());
    return accessor;
}

TagProcessor* Screen::doCreateTagProcessor_(sead::Heap* heap) {
    return new (heap) TagProcessor(mScreenMgr->getMessageMgr(), mScreenMgr->getFontMgr());
}

void Screen::doLoadResource_(sead::Heap* heap) {}

void Screen::doBuildLayout_(const sead::SafeString& name, nn::ui2d::ResourceAccessor* accessor) {
    ControlCreator control_creator(mButtonGroup, &mControls, &mLetterControls);
    const auto* message_set = mScreenMgr->getMessageMgr()->getLayoutMessageSet(getMessageName_());
    TextSearcher text_searcher(message_set, mTagProcessor);
    nn::ui2d::BuildResultInformation info;
    mLayout->BuildWithName(&info, GetGfxDevice(), accessor, &control_creator, &text_searcher,
                           nn::ui2d::Layout::BuildOption(), name.cstr(), false);
}

void Screen::doInitialize_(sead::Heap* heap) {}

void Screen::doOpenStart_() {}

void Screen::doOpenEnd_() {}

void Screen::doCloseStart_() {}

void Screen::doCloseEnd_() {}

bool Screen::isForceGlbMtxDirty_() const {
    return false;
}

f32 Screen::getAnimationStep_() const {
    return mScreenMgr->getAnimationStep();
}

void Screen::doDraw_(const DrawInfoEx::RenderBufferInfo* info) {
    if (!mIsInitialized || mIsHidden)
        return;
    if (mState == State::Closed || mCloseState == 2)
        return;

    mDrawInfo->setRenderBufferInfo(info);
    mLayout->Draw(*mDrawInfo, *info->draw_context->getCommandBuffer());
    mDrawInfo->freeDynamicTexture();
    mDrawInfo->setRenderBufferInfo(nullptr);
}

void Screen::doButtonOnStart_(AnimButton* button) {}

void Screen::doButtonOnEnd_(AnimButton* button) {}

void Screen::doButtonOffStart_(AnimButton* button) {}

void Screen::doButtonOffEnd_(AnimButton* button) {}

void Screen::doButtonDownStart_(AnimButton* button) {}

void Screen::doButtonDownEnd_(AnimButton* button) {}

void Screen::doButtonCancelStart_(AnimButton* button) {}

void Screen::doButtonCancelEnd_(AnimButton* button) {}

xlink2::SystemELink* Screen::getElinkSystem_() const {
    return nullptr;
}

void* Screen::getSlink2ResourceList_(xlink2::UserInstanceSLink* user) const {
    return nullptr;
}

s32 Screen::getSlink2LocalPropertyNum_() const {
    return 0;
}

void Screen::setSlink2PropertyDefinition_(xlink2::UserInstanceSLink* user) {}

void Screen::setDrawUnitId_(s8 draw_unit_id) {
    mDrawUnitId = draw_unit_id;
    mLayout->setDrawTargetAnim(getDrawTarget());
    if (mSLinkUser)
        mSLinkUser->setDrawTarget(getDrawTarget());
    if (mScreenMgr->isScreenActive(mId))
        mScreenMgr->activateScreen(mId);
}

void Screen::requestCapture_() {
    mIsCaptureRequested = true;
}

nn::ui2d::Pane* Screen::findPane_(const char* name) {
    return mLayout->GetRootPane()->FindPaneByName(name, true);
}

LayoutEx* Screen::findPartsLayout_(const char* name) {
    return mLayout->findPartsLayout(name);
}

ControlBase* Screen::findControlWithParentParts_(const char* name, const char* parts_name) {
    const sead::SafeString name_str = name;
    for (auto& control : mControls) {
        auto* layout = control.GetLayout()->getParentLayout();
        if (name_str == control.GetName() && layout &&
            IsEqualName(parts_name, layout->GetRootPane()->GetName())) {
            return &control;
        }
    }
    return nullptr;
}

ControlBase* Screen::findControlWithParentLayout_(const char* name, const LayoutEx* layout) {
    const sead::SafeString name_str = name;
    for (auto& control : mControls) {
        if (name_str == control.GetName() && control.GetLayout()->getParentLayout() == layout)
            return &control;
    }
    return nullptr;
}

ControlBase* Screen::findControlWithParts_(const char* name, const char* parts_name) {
    const sead::SafeString name_str = name;
    for (auto& control : mControls) {
        auto* layout = control.GetLayout();
        if (name_str == control.GetName() && layout &&
            IsEqualName(parts_name, layout->GetRootPane()->GetName())) {
            return &control;
        }
    }
    return nullptr;
}

ControlBase* Screen::findControlWithLayout_(const char* name, const LayoutEx* layout) {
    const sead::SafeString name_str = name;
    for (auto& control : mControls) {
        if (name_str == control.GetName() && control.GetLayout() == layout)
            return &control;
    }
    return nullptr;
}

void Screen::setPrimaryBoxCursorNode_(BoxCursorNode* node) {
    mPrimaryBoxCursorNode = node;
}

void Screen::setPrimaryBoxCursorNodeByTag_(s32 tag) {
    mPrimaryBoxCursorNode = findBoxCursorNodeByTag_(tag);
}

BoxCursorNode* Screen::findBoxCursorNodeByTag_(s32 tag) {
    for (auto& node : mBoxCursorNodes) {
        if (node.getButton()->GetTag() == tag)
            return &node;
    }
    return nullptr;
}

void Screen::setPrimaryBoxCursorNodeByButton_(const AnimButton* button) {
    mPrimaryBoxCursorNode = findBoxCursorNodeByButton_(button);
}

void Screen::moveBoxCursor_(BoxCursorNode* node) {
    if (auto* box_cursor_mgr = mScreenMgr->getBoxCursorMgr())
        box_cursor_mgr->moveBoxCursor(node);
}

void Screen::moveBoxCursorByTag_(s32 tag) {
    if (auto* node = findBoxCursorNodeByTag_(tag))
        moveBoxCursor_(node);
}

void Screen::moveBoxCursorByButton_(const AnimButton* button) {
    if (auto* node = findBoxCursorNodeByButton_(button))
        moveBoxCursor_(node);
}

void Screen::adjustPaneSizeToTextSizeAll_(LayoutEx* layout) {
    iteratePaneForAdjustPaneSizeToTextSize_(layout->GetRootPane(), layout);
}

void Screen::createRestAnimators_() {}

void Screen::muteNextNoOperationButtonOnSE_() {
    mIsButtonOnSoundEnabled = false;
}

void Screen::createSoundLink2User_(sead::Heap* heap) {
    auto* user = new (heap) SoundLink2User;
    user->initialize(heap, mName.cstr(), getSlink2LocalPropertyNum_(), nullptr,
                     setPropertyDefinitionCallbackStatic_, this);

    auto* reader =
        static_cast<aal::IAssetInfoReadable*>(getSlink2ResourceList_(user->getUserInstance()));
    if (user->getUserInstance())
        user->getUserInstance()->setAssetInfoReader(reader);

    user->setDrawTarget(getDrawTarget());
    user->setButtonProperty(0);
    mSLinkUser = user;
}

}  // namespace eui
