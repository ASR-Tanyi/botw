#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include "eui/euiDrawTarget.h"

namespace sead {
class FrameHeap;
class Heap;
}  // namespace sead

namespace eui {

class ArcResourceMgr;
class BoxCursorMgr;
class BoxCursorNode;
class ConstantBuffer;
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

class ScreenMgr {
    SEAD_SINGLETON_DISPOSER(ScreenMgr)
    ScreenMgr();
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

    void update();
    void updateScreenAll();
    void unloadScreen(s32 id);
    void resetScreenId(s32 id);
    void activateScreen(s32 id);
    void inactivateScreen(s32 id);
    void eraseBoxCursorNodeFromRouteNodes(const BoxCursorNode* node);

    BoxCursorMgr* getBoxCursorMgr() const { return mBoxCursorMgr; }
    DrawTarget getDrawTarget(s8 draw_unit_id) const {
        return mScreenInfo->getDrawTarget(draw_unit_id);
    }
    ArcResourceMgr* getArcResourceMgr() const { return mArcResourceMgr; }
    MessageMgr* getMessageMgr() const { return mMessageMgr; }
    FontMgr* getFontMgr() const { return mFontMgr; }
    ConstantBuffer* getConstantBuffer() const { return mConstantBuffer; }

private:
    /* 0x028 */ sead::Buffer<Screen*> mScreens;
    /// Negative if the screen is not active.
    /* 0x038 */ sead::Buffer<s8> mDrawUnitIds;
    /* 0x048 */ IScreenInfo* mScreenInfo = nullptr;
    // TODO: this is a nn::ui2d::GraphicsResource.
    /* 0x050 */ u8 mGraphicsResource[0xb08 - 0x50];
    /* 0xb08 */ sead::hostio::Node mNode;
    /* 0xb10 */ ArcResourceMgr* mArcResourceMgr = nullptr;
    /* 0xb18 */ BoxCursorMgr* mBoxCursorMgr = nullptr;
    /* 0xb20 */ f32 _b20 = 1.0f;
    // TODO: this is a SharcArchive.
    /* 0xb28 */ void* mMultiFilterArchive;
    /* 0xb30 */ MessageMgr* mMessageMgr = nullptr;
    /* 0xb38 */ FontMgr* mFontMgr = nullptr;
    /* 0xb40 */ sead::SafeArray<bool, 2> _b40;
    /* 0xb42 */ bool _b42 = false;
    /* 0xb48 */ ConstantBuffer* mConstantBuffer = nullptr;
};
static_assert(sizeof(ScreenMgr) == 0xb50);

}  // namespace eui
