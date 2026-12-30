#include "KingSystem/System/UI/ScreenBaseEx.h"
#include <eui/euiAnimButton.h>
#include <eui/euiBoxCursorMgr.h>
#include <eui/euiPartsEx.h>
#include <eui/euiScreenMgr.h>
#include <nn/ui2d/ui2d_DynamicCast.h>
#include "KingSystem/Framework/frmSeadController.h"
#include "KingSystem/System/UI/DemoAnim.h"
#include "KingSystem/System/UIGlue.h"
#include "KingSystem/World/worldEnvMgr.h"
#include "KingSystem/World/worldManager.h"

namespace ksys::ui {

const frm::State<ScreenBaseEx> ScreenBaseEx::StateID_Init{
    "::StateID_Init", &ScreenBaseEx::initEnter, &ScreenBaseEx::initRun, &ScreenBaseEx::initLeave,
    &ScreenBaseEx::initReceiveMessage};

ScreenBaseEx::ScreenBaseEx() : mStateMachine(this, StateID_Init), mActorMessageTransceiver(*this) {
    mEvents = 0;
    mScreenFlags = 0xffff;
    mScreenFlags.reset(u16(ScreenFlag::WasHitTestEnabled) | u16(ScreenFlag::HitTestSuspended));
    mSunLightAnimators.clear();
}

ScreenBaseEx::~ScreenBaseEx() {
    for (auto it = mAllControls.begin(), end = mAllControls.end(); it != end;) {
        auto current = it;
        ++it;
        mAllControls.erase(current);
        delete &*current;
    }
    mControlArray.freeBuffer();
    mControlNums.freeBuffer();
}

Control* ScreenBaseEx::getControl(s32 def_idx, s32 idx) const {
    if (u32(def_idx) >= u32(mControlNums.size()))
        return nullptr;
    if (idx >= mControlNums(def_idx))
        return nullptr;

    s32 offset = 0;
    for (s32 i = 0; i < def_idx; ++i)
        offset += mControlNums[i];
    return mControlArray[offset + idx];
}

s32 ScreenBaseEx::getControlNum(s32 def_idx) const {
    if (!mControlNums.isBufferReady())
        return 0;
    if (u32(def_idx) >= u32(mControlNums.size()))
        return 0;
    return mControlNums(def_idx);
}

void ScreenBaseEx::forceOffDecidedButton() {
    const auto action = eui::ScreenMgr::instance()->getBoxCursorMgr()->getAction();
    if (action == eui::BoxCursorMgr::Action::Decide ||
        action == eui::BoxCursorMgr::Action::DecideRepeat) {
        if (mLastBoxCursorNode)
            mLastBoxCursorNode->getButton()->ForceOff();
    }
}

void ScreenBaseEx::suspendHitTest() {
    if (mScreenFlags.isOn(u16(ScreenFlag::HitTestSuspended)))
        return;
    mScreenFlags.set(u16(ScreenFlag::HitTestSuspended));
    mScreenFlags.change(u16(ScreenFlag::WasHitTestEnabled), mButtonGroup->IsHitTestEnabled());
    mButtonGroup->SetHitTestEnabled(false);
}

void ScreenBaseEx::resumeHitTest() {
    if (!mScreenFlags.isOn(u16(ScreenFlag::HitTestSuspended)))
        return;
    mButtonGroup->SetHitTestEnabled(mScreenFlags.isOn(u16(ScreenFlag::WasHitTestEnabled)));
    mScreenFlags.reset(u16(ScreenFlag::WasHitTestEnabled) | u16(ScreenFlag::HitTestSuspended));
}

bool ScreenBaseEx::isSeadController() const {
    getSeadController();
    return false;
}

frm::SeadController* ScreenBaseEx::getSeadController() const {
    if (!mUIController)
        return nullptr;
    return sead::DynamicCast<frm::SeadController>(mUIController->getController());
}

void ScreenBaseEx::initEnter() {}

void ScreenBaseEx::initRun() {}

void ScreenBaseEx::initLeave() {}

void ScreenBaseEx::openForDemo(f32 start_frame) {
    mDemoStartFrame = start_frame;
    onOpenForDemo_();
    open(OpenOption_4);
}

void ScreenBaseEx::updateDemoFrame(f32 frame) {
    if (mDemoStartFrame < frame)
        closeForDemo();

    if (mTimelineAnimators.size() > 0) {
        for (auto it = mTimelineAnimators.begin(), end = mTimelineAnimators.end(); it != end;
             ++it) {
            auto* layout = it->GetLayout();
            if (nn::font::IsDerivedFrom<eui::LayoutEx>(layout)) {
                updateDemoAnimators(mDemoStartFrame + 1.0f, frame + 1.0f, &*it, nullptr,
                                    layout->getLoopAnimator());
            }
        }
    } else {
        updateDemoAnimators(mDemoStartFrame, frame, mLayout->getOpenAnimator(),
                            mLayout->getCloseAnimator(), mLayout->getLoopAnimator());
    }
}

void ScreenBaseEx::updatePartsDemoFrame(f32 frame, const sead::SafeString& parts_name) {
    if (mDemoStartFrame < frame)
        closeForDemo();

    if (auto* layout = mLayout->findPartsLayout(parts_name.cstr())) {
        updateDemoAnimators(mDemoStartFrame, frame, layout->getOpenAnimator(),
                            layout->getCloseAnimator(), layout->getLoopAnimator());
    }
}

void ScreenBaseEx::closeForDemo() {
    mDemoStartFrame = 0.0;
    close(CloseOption_4);
}

void ScreenBaseEx::setDemoAnimator(const sead::SafeString& tag_name) {
    mDemoAnimator = mLayout->findAnimator(tag_name.cstr());
}

void ScreenBaseEx::stopDemoAnimatorAtFrame(f32 frame) {
    if (!mDemoAnimator)
        return;
    const f32 frame_max = mDemoAnimator->GetFrameMax();
    if (frame > 0.0f && frame_max >= frame)
        mDemoAnimator->Stop(frame);
}

void ScreenBaseEx::resetDemoAnimator() {
    mDemoAnimator = nullptr;
}

void ScreenBaseEx::onDeactivate_() {
    mIsDeactivateRequested = false;
    mScreenFlags.set(u16(ScreenFlag::_20));
    mScreenMgr->inactivateScreen(mId);
}

void ScreenBaseEx::notifyInitialized() {
    onInitialized_();
    for (auto& control : mControlArray)
        control.notifyInitialized();
}

void ScreenBaseEx::notifyBeforeStageGen() {
    onBeforeStageGen_();
    for (auto& control : mControlArray)
        control.notifyBeforeStageGen();
}

void ScreenBaseEx::notifyStageLoaded() {
    onStageLoaded_();
    for (auto& control : mControlArray)
        control.notifyStageLoaded();
}

void ScreenBaseEx::notifyStageUnload() {
    onStageUnload_();
    for (auto& control : mControlArray)
        control.notifyStageUnload();
}

void ScreenBaseEx::notifyReload() {
    if (!isResidentScreen(mId))
        close(CloseOption_4);

    onReload_();
    for (auto& control : mControlArray)
        control.notifyReload();
}

void ScreenBaseEx::notifyEvent6() {
    onEvent6_();
    for (auto& control : mControlArray)
        control.notifyEvent6();
}

void ScreenBaseEx::notifyEvent7() {
    onEvent7_();
    for (auto& control : mControlArray)
        control.notifyEvent7();
}

void ScreenBaseEx::notifyDeactivate() {
    onDeactivate_();
    for (auto& control : mControlArray)
        control.notifyDeactivate();
}

void ScreenBaseEx::notifyReset() {
    onReset_();
    for (auto& control : mControlArray)
        control.notifyReset();
}

void ScreenBaseEx::notifyPlayerReset() {
    onPlayerReset_();
    for (auto& control : mControlArray)
        control.notifyPlayerReset();
}

void ScreenBaseEx::open(OpenOption option) {
    mIsDeactivateRequested = false;
    if (isScreenInStageUnloadList(mId))
        mScreenFlags.reset(u16(ScreenFlag::_20));
    ScreenBase::open(option);
}

void ScreenBaseEx::close(CloseOption option) {
    const bool in_unload_list = isScreenInStageUnloadList(mId);
    if (option != CloseOption_3 && in_unload_list) {
        if (getState() == State::Closed) {
            if (!mIsDeactivateRequested)
                mScreenFlags.set(u16(ScreenFlag::_20));
        } else if (s32(getState()) != State::Closing) {
            mIsDeactivateRequested = true;
        }
    }
    ScreenBase::close(option);
}

void ScreenBaseEx::update() {
    mEvents = 0;
    if (!mScreenFlags.isOn(u16(ScreenFlag::Update)))
        return;

    ScreenBase::update();
    onPostUpdate_();
    for (auto& control : mControlArray)
        control.postUpdate();

    if (mIsDeactivateRequested && isClosed())
        notifyDeactivate();
}

void ScreenBaseEx::updateButton_() {
    if (mScreenFlags.isOn(u16(ScreenFlag::UpdateButton)))
        ScreenBase::updateButton_();
}

void ScreenBaseEx::updateControl_() {
    if (mScreenFlags.isOn(u16(ScreenFlag::UpdateControl)))
        ScreenBase::updateControl_();
}

void ScreenBaseEx::updateAnimator_() {
    if (mScreenFlags.isOn(u16(ScreenFlag::UpdateAnimator)))
        ScreenBase::updateAnimator_();
}

void ScreenBaseEx::doAfterBuildLayout_(sead::Heap* heap) {
    onAfterBuildLayout_(heap);
    for (auto& control : mControlArray)
        control.afterBuildLayout(heap);
}

inline void ScreenBaseEx::initTimelineAnimators_(eui::LayoutEx* layout, sead::Heap* heap) {
    if (!layout)
        return;

    if (layout->GetAnimResourceData("TimeLineDemoIn_00")) {
        const s32 num = createTimelineAnimators_(layout, "TimeLineDemoIn_00");
        if (num > 0) {
            mTimelineAnimators.allocBuffer(num, heap);
            collectTimelineAnimators_(&mTimelineAnimators, layout, "TimeLineDemoIn_00");
        }
    }
    layout->tryCreateAnimatorAuto("TimeLineDemo_00", false);
}

void ScreenBaseEx::doInitialize_(sead::Heap* heap) {
    ScreenBase::doInitialize_(heap);
    mInitialDrawUnitId = mDrawUnitId;
    mInitialIsTouchDevice = mIsTouchDevice;
    initializeMessageTransceivers_();
    initializePaneTouchCheckers_(heap);
    registerParamPanes_();
    initSunLightAnimators_(mLayout);
    initTimelineAnimators_(mLayout, heap);

    for (auto& control : mControlArray)
        control.initialize(heap);
    onInitialize_(heap);
    sub_71010A9B44(isDebugBoardInactive());
    onInitializeEnd_(heap);

    mScreenFlags.set(u16(ScreenFlag::Update) | u16(ScreenFlag::UpdateContents) |
                     u16(ScreenFlag::UpdateButton) | u16(ScreenFlag::UpdateControl) |
                     u16(ScreenFlag::UpdateAnimator));
    mScreenFlags.change(u16(ScreenFlag::_20), !isScreenInStageUnloadList(mId));
    mIsDeactivateRequested = false;
}

void ScreenBaseEx::initSunLightAnimators_(eui::LayoutEx* layout) {
    if (!layout)
        return;

    if (layout->GetAnimResourceData("SunLight")) {
        if (auto* animator = layout->tryCreateAnimatorAuto("SunLight", false)) {
            if (mSunLightAnimators.isFull())
                return;
            animator->StopAtMin();
            mSunLightAnimators.pushBack(animator);
        }
    }

    for (auto& parts_pane : layout->GetPartsPaneList())
        initSunLightAnimators_(nn::ui2d::DynamicCast<eui::LayoutEx*>(parts_pane.GetLayout()));
}

void ScreenBaseEx::doUpdate_() {
    if (!mScreenFlags.isOn(u16(ScreenFlag::UpdateContents)))
        return;

    updateSunLightAnimators_();
    updatePaneTouchCheckers_();
    onUpdate_();
    for (auto& control : mControlArray)
        control.update();
}

void ScreenBaseEx::updateSunLightAnimators_() {
    if (mSunLightAnimators.isEmpty())
        return;

    auto* world_mgr = world::Manager::instance();
    if (!world_mgr)
        return;

    const f32 frame = world_mgr->getEnvMgr()->getExposure();
    if (frame == mSunLightFrame)
        return;

    f32 frame_max = 0.0;
    if (mSunLightAnimators.size() > 0)
        frame_max = mSunLightAnimators.unsafeAt(0)->GetFrameMax();

    for (auto it = mSunLightAnimators.begin(), end = mSunLightAnimators.end(); it != end; ++it) {
        auto* animator = it.operator->();
        if (!animator)
            continue;
        if (frame < 0.0f)
            animator->Stop(0.0);
        else if (frame > frame_max)
            animator->Stop(frame_max);
        else
            animator->Stop(frame);
    }
    mSunLightFrame = frame;
}

void ScreenBaseEx::doOpenStart_() {
    mEvents.set(u8(Event::OpenStart));
    mButtonGroup->ForceOffAll();
    if (isEnableControl())
        clearControllerInput();
    onOpenStart_();
    for (auto& control : mControlArray)
        control.notifyOpenStart();
}

void ScreenBaseEx::doOpenEnd_() {
    mEvents.set(u8(Event::OpenEnd));
    onOpenEnd_();
    for (auto& control : mControlArray)
        control.notifyOpenEnd();
}

void ScreenBaseEx::doCloseStart_() {
    mEvents.set(u8(Event::CloseStart));
    if (isEnableControl())
        clearControllerInput();
    onCloseStart_();
    for (auto& control : mControlArray)
        control.notifyCloseStart();
}

void ScreenBaseEx::doCloseEnd_() {
    mEvents.set(u8(Event::CloseEnd));
    onCloseEnd_();
    for (auto& control : mControlArray)
        control.notifyCloseEnd();
    if (isScreenInStageUnloadList(mId))
        mScreenMgr->activateScreen(mId);
}

void ScreenBaseEx::doButtonOnStart_(eui::AnimButton* button) {
    callButtonOnStart_(button);
}

void ScreenBaseEx::callButtonOnStart_(eui::AnimButton* button) {
    if (button && mScreenMgr->getBoxCursorMgr()) {
        const auto* hit_button = mButtonGroup->GetHitButton();
        const bool is_enabled =
            mScreenMgr->getBoxCursorMgr()->isEnabled(eui::DrawTarget(eui::DrawTarget::Drc));
        if (hit_button && hit_button == button && !is_enabled) {
            // Move the box cursor to the button that is being touched.
            if (auto* node = findBoxCursorNodeByTag_(button->GetTag()))
                moveBoxCursor_(node);
        }
    }

    onButtonOnStart_(button);
    for (auto& control : mControlArray)
        control.notifyButtonOnStart(button);
}

void ScreenBaseEx::doButtonOnEnd_(eui::AnimButton* button) {
    callButtonOnEnd_(button);
}

void ScreenBaseEx::callButtonOnEnd_(eui::AnimButton* button) {
    onButtonOnEnd_(button);
    for (auto& control : mControlArray)
        control.notifyButtonOnEnd(button);
}

void ScreenBaseEx::doButtonOffStart_(eui::AnimButton* button) {
    callButtonOffStart_(button);
}

void ScreenBaseEx::callButtonOffStart_(eui::AnimButton* button) {
    onButtonOffStart_(button);
    for (auto& control : mControlArray)
        control.notifyButtonOffStart(button);
}

void ScreenBaseEx::doButtonOffEnd_(eui::AnimButton* button) {
    callButtonOffEnd_(button);
}

void ScreenBaseEx::callButtonOffEnd_(eui::AnimButton* button) {
    onButtonOffEnd_(button);
    for (auto& control : mControlArray)
        control.notifyButtonOffEnd(button);
}

void ScreenBaseEx::doButtonDownStart_(eui::AnimButton* button) {
    callButtonDownStart_(button);
}

void ScreenBaseEx::callButtonDownStart_(eui::AnimButton* button) {
    onButtonDownStart_(button);
    for (auto& control : mControlArray)
        control.notifyButtonDownStart(button);
}

void ScreenBaseEx::doButtonDownEnd_(eui::AnimButton* button) {
    callButtonDownEnd_(button);
}

void ScreenBaseEx::callButtonDownEnd_(eui::AnimButton* button) {
    onButtonDownEnd_(button);
    for (auto& control : mControlArray)
        control.notifyButtonDownEnd(button);
}

void ScreenBaseEx::doButtonCancelStart_(eui::AnimButton* button) {
    callButtonCancelStart_(button);
}

void ScreenBaseEx::callButtonCancelStart_(eui::AnimButton* button) {
    onButtonCancelStart_(button);
    for (auto& control : mControlArray)
        control.notifyButtonCancelStart(button);
}

void ScreenBaseEx::doButtonCancelEnd_(eui::AnimButton* button) {
    callButtonCancelEnd_(button);
}

void ScreenBaseEx::callButtonCancelEnd_(eui::AnimButton* button) {
    onButtonCancelEnd_(button);
    for (auto& control : mControlArray)
        control.notifyButtonCancelEnd(button);
}

void ScreenBaseEx::doDraw_(const eui::DrawInfoEx::RenderBufferInfo* info) {
    ScreenBase::doDraw_(info);
}

void ScreenBaseEx::createControls_(const ControlDefTable* defs) {
    mControlDefs = defs;
    if (!defs)
        return;

    const s32 num_defs = defs->size();
    auto* heap = mHeap;
    if (heap) {
        mControlNums.tryAllocBuffer(num_defs, heap);
        if (!mControlNums.isBufferReady())
            return;
    }
    mControlNums.fill(0);

    // Find the controls. They are updated by this class instead of eui::Screen.
    for (s32 i = 0; i < num_defs; ++i) {
        const sead::SafeString name = (*mControlDefs)[i].name;
        for (auto it = mControls.begin(), end = mControls.end(); it != end;) {
            auto current = it;
            ++it;

            const sead::SafeString control_name = current->GetName();
            switch ((*mControlDefs)[i].type) {
            case ControlDef::Type::Single:
                if (control_name != name)
                    continue;
                break;
            case ControlDef::Type::Numbered:
                if (control_name.comparen(name, name.calcLength()) != 0)
                    continue;
                break;
            default:
                continue;
            }

            auto* control = nn::ui2d::DynamicCast<Control*>(&*current);
            if (!control)
                continue;

            ++mControlNums[i];
            mAllControls.push_back(*control);
            mControls.erase(current);
            if ((*mControlDefs)[i].type == ControlDef::Type::Single)
                break;
        }
    }

    s32 num_controls = 0;
    for (s32 i = 0, n = mControlNums.size(); i < n; ++i)
        num_controls += mControlNums[i];

    if (heap) {
        mControlArray.allocBuffer(num_controls, heap);
        if (!mControlArray.isBufferReady())
            return;
    }

    for (s32 i = 0; i < num_defs; ++i) {
        const sead::SafeString name = (*mControlDefs)[i].name;
        switch ((*mControlDefs)[i].type) {
        case ControlDef::Type::Single:
            for (auto& control : mAllControls) {
                if (name == control.GetName()) {
                    mControlArray.pushBack(&control);
                    break;
                }
            }
            break;
        case ControlDef::Type::Numbered: {
            s32 j = 0;
            do {
                if (j >= mControlNums[i])
                    break;

                const sead::FormatFixedSafeString<64> numbered_name("%s%02d", name.cstr(), j);
                for (auto& control : mAllControls) {
                    if (numbered_name == control.GetName()) {
                        mControlArray.pushBack(&control);
                        break;
                    }
                }
            } while (num_controls > j++);
            break;
        }
        }
    }
}

s32 ScreenBaseEx::createTimelineAnimators_(eui::LayoutEx* layout,
                                           const sead::SafeString& tag_name) {
    s32 num = 0;
    if (layout->GetAnimResourceData(tag_name.cstr()) &&
        layout->tryCreateAnimatorAuto(tag_name.cstr(), false)) {
        num = 1;
    }

    for (auto& parts_pane : layout->GetPartsPaneList()) {
        if (auto* parts_layout = nn::ui2d::DynamicCast<eui::LayoutEx*>(parts_pane.GetLayout())) {
            num += createTimelineAnimators_(parts_layout, tag_name);
        }
    }
    return num;
}

void ScreenBaseEx::collectTimelineAnimators_(AnimatorArray* animators, eui::LayoutEx* layout,
                                             const sead::SafeString& tag_name) {
    if (!animators || animators->capacity() < 1)
        return;

    if (layout->GetAnimResourceData(tag_name.cstr())) {
        if (auto* animator = layout->findAnimator(tag_name.cstr()))
            animators->pushBack(animator);
    }

    for (auto& parts_pane : layout->GetPartsPaneList()) {
        if (auto* parts_layout = nn::ui2d::DynamicCast<eui::LayoutEx*>(parts_pane.GetLayout())) {
            collectTimelineAnimators_(animators, parts_layout, tag_name);
        }
    }
}

}  // namespace ksys::ui
