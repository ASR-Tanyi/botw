#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <nn/ui2d/ui2d_GraphicsResource.h>
#include "eui/euiConstantBuffer.h"
#include "eui/euiDrawInfoEx.h"
#include "eui/euiDrawTarget.h"
#include "eui/euiSharcArchive.h"

namespace sead {
class FrameHeap;
class Heap;
}  // namespace sead

namespace eui {

class ArcResourceMgr;
class BoxCursorMgr;
class BoxCursorNode;
class FontMgr;
class MessageMgr;
class Screen;

/// Creates screens and provides information about them.
// TODO: rename
class IScreenInfo {
public:
    virtual ~IScreenInfo();
    virtual Screen* createScreen(sead::Heap* heap, s32 id) = 0;
    virtual const char* getScreenName(s32 id) const = 0;
    virtual s32 getScreenNum() const = 0;
    virtual DrawTarget getDrawTarget(s8 draw_unit_id) const = 0;
};

class ScreenMgr : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(ScreenMgr)
    ScreenMgr() { mIsHitAllowed.fill(true); }
    virtual ~ScreenMgr();

public:
    /// Iterates over the active screens.
    class ScreenIterator {
    public:
        ScreenIterator(const ScreenMgr* mgr, s32 idx)
            : mMgr(mgr), mDrawUnitIds(mgr->mDrawUnitIds.getBufferPtr()), mIdx(idx) {
            skipInactive_();
        }

        ScreenIterator& operator++() {
            ++mIdx;
            skipInactive_();
            return *this;
        }
        Screen& operator*() const { return *mMgr->mScreens(mIdx); }
        Screen* operator->() const { return mMgr->mScreens(mIdx); }
        bool operator==(const ScreenIterator& rhs) const { return mIdx == rhs.mIdx; }
        bool operator!=(const ScreenIterator& rhs) const { return mIdx != rhs.mIdx; }

    private:
        void skipInactive_() {
            while (mIdx < mMgr->mScreens.size() && mDrawUnitIds[mIdx] < 0)
                ++mIdx;
        }

        const ScreenMgr* mMgr;
        const s8* mDrawUnitIds;
        s32 mIdx;
    };

    ScreenIterator begin() const { return ScreenIterator(this, 0); }
    ScreenIterator end() const { return ScreenIterator(this, mDrawUnitIds.size()); }

    struct InitializeArg {
        sead::Heap* heap;
        IScreenInfo* screen_info;
        ArcResourceMgr* arc_resource_mgr;
        /// Optional.
        BoxCursorMgr* box_cursor_mgr;
        /// Optional. An archive that contains the parameters of filters.
        void* multi_filter_archive;
        u32 multi_filter_archive_size;
        /// Effects are added to the group with this index plus the draw unit ID of the screen.
        u8 effect_group_base;
        /// The instance is used if this is null.
        MessageMgr* message_mgr;
        /// The instance is used if this is null.
        FontMgr* font_mgr;
        s32 char_num_max;
        ConstantBuffer::InitConfig constant_buffer_config;
    };

    void initialize(const InitializeArg& arg);
    void update();
    void updateScreenAll();
    void draw(s8 draw_unit_id, const DrawInfoEx::RenderBufferInfo* info);
    const void* getMultiFilterParameterData(const sead::SafeString& path) const;
    void unloadScreen(s32 id);
    void resetScreenId(s32 id);
    void activateScreen(s32 id);
    void inactivateScreen(s32 id);
    void eraseBoxCursorNodeFromRouteNodes(const BoxCursorNode* node);

    Screen* getScreen(s32 id) const { return mScreens[id]; }
    BoxCursorMgr* getBoxCursorMgr() const { return mBoxCursorMgr; }
    DrawTarget getDrawTarget(s8 draw_unit_id) const {
        return mScreenInfo->getDrawTarget(draw_unit_id);
    }
    bool isScreenActive(s32 id) const { return mDrawUnitIds[id] >= 0; }
    bool isHitAllowed(s8 draw_unit_id) const { return mIsHitAllowed[getDrawTarget(draw_unit_id)]; }
    void disallowHit(s8 draw_unit_id) { mIsHitAllowed[getDrawTarget(draw_unit_id)] = false; }
    u8 getEffectGroupBase() const { return mEffectGroupBase; }
    f32 getAnimationStep() const { return mAnimationStep; }
    nn::ui2d::GraphicsResource* getGraphicsResource() { return &mGraphicsResource; }
    ArcResourceMgr* getArcResourceMgr() const { return mArcResourceMgr; }
    MessageMgr* getMessageMgr() const { return mMessageMgr; }
    FontMgr* getFontMgr() const { return mFontMgr; }
    ConstantBuffer* getConstantBuffer() const { return mConstantBuffer; }

protected:
    Screen* loadScreenImpl_(sead::Heap* heap, s32 id, s8 draw_unit_id, bool is_touch_device,
                            sead::FrameHeap* frame_heap);

private:
    /* 0x028 */ sead::Buffer<Screen*> mScreens;
    /// Negative if the screen is not active.
    /* 0x038 */ sead::Buffer<s8> mDrawUnitIds;
    /* 0x048 */ IScreenInfo* mScreenInfo = nullptr;
    /* 0x050 */ nn::ui2d::GraphicsResource mGraphicsResource;
    /* 0xb08 */ sead::hostio::Node mNode;
    /* 0xb10 */ ArcResourceMgr* mArcResourceMgr = nullptr;
    /* 0xb18 */ BoxCursorMgr* mBoxCursorMgr = nullptr;
    /* 0xb20 */ f32 mAnimationStep = 1.0f;
    /* 0xb28 */ SharcArchive mMultiFilterArchive;
    /* 0xb30 */ MessageMgr* mMessageMgr = nullptr;
    /* 0xb38 */ FontMgr* mFontMgr = nullptr;
    /// Whether the buttons of screens that have not been updated yet can be hit. For each draw
    /// target.
    /* 0xb40 */ sead::SafeArray<bool, 2> mIsHitAllowed;
    /* 0xb42 */ u8 mEffectGroupBase = 0;
    /* 0xb48 */ ConstantBuffer* mConstantBuffer = nullptr;
};
static_assert(sizeof(ScreenMgr) == 0xb50);

}  // namespace eui
