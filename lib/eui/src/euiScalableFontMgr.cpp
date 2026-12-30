#include "eui/euiScalableFontMgr.h"
#include <nn/ui2d/ui2d_DynamicCast.h>
#include <prim/seadScopedLock.h>
#include <thread/seadThreadUtil.h>
#include "eui/euiFontMgr.h"
#include "eui/euiMessageTag.h"
#include "eui/euiUtil.h"

namespace eui {

ScalableFontMgr::ScalableFontMgr() = default;

ScalableFontMgr::~ScalableFontMgr() {
    mThread->quit(false);
    mThread->waitDone();
    delete mThread;
}

ScalableFontMgr::InitializeArg::InitializeArg()
    : thread_priority(sead::ThreadUtil::ConvertPrioritySeadToPlatform(17)),
      thread_affinity(sead::CoreId::cMain) {}

void ScalableFontMgr::initialize(const InitializeArg& arg) {
    sead::Graphics::instance()->lockDrawContext();

    {
        nn::font::TextureCache::InitializeArg texture_cache_arg = *arg.texture_cache_arg;
        texture_cache_arg.pAllocateFunction = NwAllocator::ui2dAllocateFunction;
        texture_cache_arg.pUserDataForAllocateFunction = arg.heap;
        mTextureCache = new (arg.heap) nn::font::TextureCache;
        mTextureCache->Initialize(GetGfxDevice(), texture_cache_arg, nullptr, 0, 0);
        mTextureCache->RegisterTextureViewToDescriptorPool(RegisterSlotForTexture, nullptr);
    }

    mFonts.tryAllocBuffer(arg.num_fonts, arg.heap);
    for (auto it = mFonts.begin(), end = mFonts.end(); it != end; ++it) {
        const FontArg& font_arg = arg.fonts[it.getIndex()];
        it->name = font_arg.name;

        nn::font::ScalableFont::InitializeArg init_arg;
        init_arg.SetDefault();
        init_arg.pTextureCache = mTextureCache;
        init_arg.fontSize = font_arg.size;
        init_arg.fontFace = font_arg.face;
        init_arg.isIgnorePalt = true;
        it->font.Initialize(init_arg);
    }

    mThread = new (arg.heap) UpdateTextureCacheThread(mTextureCache, arg.heap, arg.thread_priority);
    mThread->setAffinity(arg.thread_affinity);
    mThread->start();

    sead::Graphics::instance()->unlockDrawContext();
}

void ScalableFontMgr::update() {
    if (mIsUpdating) {
        if (mThread->isRunning())
            return;
        mTextureCache->CompleteTextureCache();
        mIsUpdating = false;
        ++mUpdateCount;
        return;
    }

    if (mIsResetRequested) {
        mTextureCache->ResetTextureCache();
        for (auto& font : mFonts)
            font.font.RegisterAlternateCharGlyph();
        ++mUpdateCount;
        mIsResetRequested = false;
        return;
    }

    if (mIsUpdateRequested) {
        auto* thread = mThread;
        thread->setRunning(true);
        if (thread->sendMessage(1, sead::MessageQueue::BlockType::NonBlocking)) {
            mIsUpdateRequested = false;
            mIsUpdating = true;
        } else {
            thread->setRunning(false);
        }
    }
}

const nn::font::ScalableFont* ScalableFontMgr::getFont(const sead::SafeString& name) {
    for (auto& font : mFonts) {
        if (name == font.name)
            return &font.font;
    }
    return nullptr;
}

// NON_MATCHING: regalloc
bool ScalableFontMgr::registerGlyphs(const char16* text, u32 length,
                                     const nn::font::ScalableFont* font, const FontMgr* font_mgr) {
    if (length == 0)
        return true;
    if (mIsUpdating)
        return false;

    const auto lock = sead::makeScopedLock(mCriticalSection);

    u32 size = font->GetWidth();
    u16 face = font->GetFontFace();
    bool is_available = true;
    for (u32 i = 0; i < length;) {
        const char16* next = text + i;
        const char16 c = *next;
        if (!IsMessageTag(c)) {
            if (c >= ' ')
                is_available &= !mTextureCache->RegisterGlyph(c, size, face, -1);
            ++i;
            continue;
        }

        const auto* tag = GetMessageTag(&next, next);
        if (tag->group == MessageTagGroup_System) {
            const auto* params = static_cast<const u16*>(tag->getParams());
            if (tag->type == SystemTag_Font) {
                const auto* new_font = font;
                if (params[0] != 0xffff) {
                    new_font = nn::ui2d::DynamicCast<const nn::font::ScalableFont*>(
                        font_mgr->getFontByMessageIndex(params[0]));
                }
                if (new_font) {
                    size = new_font->GetWidth();
                    face = new_font->GetFontFace();
                }
            } else if (tag->type == SystemTag_Ruby) {
                const auto* ruby_font =
                    nn::ui2d::DynamicCast<const nn::font::ScalableFont*>(font_mgr->getRubyFont());
                if (!font_mgr->getRubyFont())
                    ruby_font = font;
                if (ruby_font) {
                    const u32 ruby_size = ruby_font->GetWidth();
                    const u16 ruby_length = params[1] / sizeof(char16);
                    if (ruby_length != 0) {
                        const u16 ruby_face = ruby_font->GetFontFace();
                        const u16* ruby = params + 2;
                        for (s32 j = 0; j < ruby_length; ++j) {
                            if (ruby[j] >= ' ')
                                is_available &= !mTextureCache->RegisterGlyph(ruby[j], ruby_size,
                                                                              ruby_face, -1);
                        }
                    }
                }
            }
        }
        i = CalcTextLength(text, next);
    }

    if (!is_available)
        mIsUpdateRequested = true;
    return is_available;
}

const char* ScalableFontMgr::findFontName(const nn::font::ScalableFont* font) const {
    for (const auto& entry : mFonts) {
        if (&entry.font == font)
            return entry.name.cstr();
    }
    return nullptr;
}

inline ScalableFontMgr::UpdateTextureCacheThread::UpdateTextureCacheThread(
    nn::font::TextureCache* texture_cache, sead::Heap* heap, s32 priority)
    : Thread("UpdateTextureCacheThread", heap, priority, sead::MessageQueue::BlockType::Blocking,
             0x7fffffff, 0x8000, 32),
      mTextureCache(texture_cache) {}

void ScalableFontMgr::UpdateTextureCacheThread::calc_(sead::MessageQueue::Element msg) {
    mTextureCache->UpdateTextureCache();
    mIsRunning = false;
}

}  // namespace eui
