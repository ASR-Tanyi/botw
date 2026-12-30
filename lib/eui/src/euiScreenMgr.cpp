#include "eui/euiScreenMgr.h"
#include <gfx/seadGraphics.h>
#include <heap/seadFrameHeap.h>
#include <heap/seadHeapMgr.h>
#include "eui/euiBoxCursorMgr.h"
#include "eui/euiFontMgr.h"
#include "eui/euiMessageMgr.h"
#include "eui/euiScalableFontMgr.h"
#include "eui/euiScreen.h"
#include "eui/euiUtil.h"

namespace eui {

SEAD_SINGLETON_DISPOSER_IMPL(ScreenMgr)

ScreenMgr::~ScreenMgr() {
    auto* heap = sead::HeapMgr::instance()->findContainHeap(mScreens.getBufferPtr());
    if (heap) {
        NwAllocator::initialize(heap);
        mGraphicsResource.UnregisterCommonSamplerSlot(UnregisterSlotForSampler, nullptr);
        mGraphicsResource.Finalize(GetGfxDevice());
        NwAllocator::finalize();
    }
}

void ScreenMgr::initialize(const InitializeArg& arg) {
    const s32 num_screens = arg.screen_info->getScreenNum();
    NwAllocator::initialize(arg.heap);

    if (num_screens > 0) {
        mScreens.tryAllocBuffer(num_screens, arg.heap);
        mDrawUnitIds.tryAllocBuffer(num_screens, arg.heap);
    }
    mScreens.fill(nullptr);
    mDrawUnitIds.fill(-1);

    mScreenInfo = arg.screen_info;
    mArcResourceMgr = arg.arc_resource_mgr;
    mBoxCursorMgr = arg.box_cursor_mgr;
    if (mBoxCursorMgr)
        mBoxCursorMgr->mScreenMgr = this;
    mMessageMgr = arg.message_mgr ? arg.message_mgr : MessageMgr::instance();
    mFontMgr = arg.font_mgr ? arg.font_mgr : FontMgr::instance();
    mEffectGroupBase = arg.effect_group_base;
    if (arg.multi_filter_archive) {
        mMultiFilterArchive.initialize(arg.heap, arg.multi_filter_archive,
                                       arg.multi_filter_archive_size);
    }

    sead::Graphics::instance()->lockDrawContext();
    mGraphicsResource.Setup(GetGfxDevice(), arg.char_num_max);
    mGraphicsResource.RegisterCommonSamplerSlot(RegisterSlotForSampler, nullptr);
    mConstantBuffer = new (arg.heap) ConstantBuffer;
    mConstantBuffer->initialize(arg.heap, arg.constant_buffer_config);
    sead::Graphics::instance()->unlockDrawContext();
    NwAllocator::finalize();
}

void ScreenMgr::update() {
    mIsHitAllowed.fill(true);
    if (auto* scalable_font_mgr = mFontMgr->getScalableFontMgr())
        scalable_font_mgr->update();
    if (mBoxCursorMgr)
        mBoxCursorMgr->update();
    mConstantBuffer->map();
    updateScreenAll();
    mConstantBuffer->unmap();
    mConstantBuffer->swap();
}

// NON_MATCHING: loop induction variables
void ScreenMgr::updateScreenAll() {
    // Screens that have a box cursor are updated after the others.
    Screen* last_screens[2];
    u32 num_last_screens = 0;

    for (auto it = mDrawUnitIds.rbegin(), end = mDrawUnitIds.rend(); it != end; ++it) {
        if (*it >= 0) {
            auto* screen = mScreens[it.getIndex()];
            if (screen->mFlags.isOff(Screen::Flag_HasBoxCursor)) {
                screen->update();
            } else if (num_last_screens < 2) {
                last_screens[num_last_screens] = screen;
                ++num_last_screens;
            }
        }
    }

    for (u32 i = 0; i < num_last_screens; ++i)
        last_screens[i]->update();
}

void ScreenMgr::draw(s8 draw_unit_id, const DrawInfoEx::RenderBufferInfo* info) {
    for (auto it = mDrawUnitIds.begin(), end = mDrawUnitIds.end(); it != end; ++it) {
        if (*it == draw_unit_id)
            mScreens[it.getIndex()]->draw(info);
    }
}

void ScreenMgr::unloadScreen(s32 id) {
    auto* screen = mScreens[id];
    if (!screen)
        return;

    mDrawUnitIds[id] = -1;
    mScreens[id] = nullptr;
    if (screen->mFlags.isOn(Screen::Flag_OwnsHeap))
        screen->mHeap->destroy();
}

void ScreenMgr::resetScreenId(s32 id) {
    mDrawUnitIds[id] = -1;
    mScreens[id] = nullptr;
}

const void* ScreenMgr::getMultiFilterParameterData(const sead::SafeString& path) const {
    if (!mMultiFilterArchive.getResource())
        return nullptr;
    return mMultiFilterArchive.getResource()->getFile(path, nullptr);
}

void ScreenMgr::inactivateScreen(s32 id) {
    mDrawUnitIds[id] = -1;
}

void ScreenMgr::activateScreen(s32 id) {
    mDrawUnitIds[id] = mScreens[id]->getDrawUnitId();
}

void ScreenMgr::eraseBoxCursorNodeFromRouteNodes(const BoxCursorNode* node) {
    for (auto* screen : mScreens) {
        if (screen)
            screen->eraseBoxCursorNodeFromRouteNodes(node);
    }
}

Screen* ScreenMgr::loadScreenImpl_(sead::Heap* heap, s32 id, s8 draw_unit_id, bool is_touch_device,
                                   sead::FrameHeap* frame_heap) {
    const char* name = mScreenInfo->getScreenName(id);

    if (!frame_heap)
        frame_heap = sead::DynamicCast<sead::FrameHeap>(heap);
    if (!frame_heap) {
        frame_heap =
            sead::FrameHeap::create(0, name, heap, 8, sead::Heap::cHeapDirection_Forward, false);
        frame_heap->enableWarning(false);
    }

    auto* screen = mScreenInfo->createScreen(frame_heap, id);
    screen->initialize(this, frame_heap, name, id, draw_unit_id, is_touch_device);
    if (frame_heap != heap) {
        frame_heap->freeTail();
        frame_heap->adjust();
    } else {
        screen->setOwnInitializeHeap(false);
    }
    mScreens[id] = screen;
    return screen;
}

}  // namespace eui
