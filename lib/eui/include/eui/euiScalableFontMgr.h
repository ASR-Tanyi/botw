#pragma once

#include <container/seadBuffer.h>
#include <mc/seadCoreInfo.h>
#include <nn/font/font_ScalableFont.h>
#include <nn/font/font_TextureCache.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include <thread/seadThread.h>

namespace eui {

class FontMgr;

/// Rasterizes the glyphs of scalable fonts.
class ScalableFontMgr {
public:
    struct FontArg {
        const char* name;
        u32 size;
        u16 face;
    };

    struct InitializeArg {
        InitializeArg();

        sead::Heap* heap = nullptr;
        const nn::font::TextureCache::InitializeArg* texture_cache_arg = nullptr;
        const FontArg* fonts = nullptr;
        s32 num_fonts = 0;
        s32 thread_priority;
        sead::CoreIdMask thread_affinity;
    };

    ScalableFontMgr();
    virtual ~ScalableFontMgr();

    void initialize(const InitializeArg& arg);
    void update();

    const nn::font::ScalableFont* getFont(const sead::SafeString& name);
    const char* findFontName(const nn::font::ScalableFont* font) const;

    // 0x0000007100be57a4 (the name is unofficial)
    /// Registers the glyphs of all characters of a message.
    /// @return whether all glyphs are already available.
    bool registerGlyphs(const char16* text, u32 length, const nn::font::ScalableFont* font,
                        const FontMgr* font_mgr);

    u32 getUpdateCount() const { return mUpdateCount; }
    bool isUpdating() const { return mIsUpdating; }

private:
    struct Font {
        sead::SafeString name;
        nn::font::ScalableFont font;
    };
    static_assert(sizeof(Font) == 0x48);

    class UpdateTextureCacheThread : public sead::Thread {
    public:
        UpdateTextureCacheThread(nn::font::TextureCache* texture_cache, sead::Heap* heap,
                                 s32 priority);

        void setRunning(bool running) { mIsRunning = running; }
        bool isRunning() const { return mIsRunning; }

    protected:
        void calc_(sead::MessageQueue::Element msg) override;

    private:
        nn::font::TextureCache* mTextureCache;
        bool mIsRunning = false;
    };
    static_assert(sizeof(UpdateTextureCacheThread) == 0x110);

    /* 0x08 */ u8 _8[0x20];
    /* 0x28 */ nn::font::TextureCache* mTextureCache = nullptr;
    /* 0x30 */ sead::Buffer<Font> mFonts;
    /* 0x40 */ sead::CriticalSection mCriticalSection;
    /* 0x80 */ UpdateTextureCacheThread* mThread = nullptr;
    /* 0x88 */ u32 mUpdateCount = 0;
    /* 0x8c */ bool mIsUpdateRequested = false;
    /* 0x8d */ bool mIsUpdating = false;
    /* 0x8e */ bool mIsResetRequested = false;
};
static_assert(sizeof(ScalableFontMgr) == 0x90);

}  // namespace eui
