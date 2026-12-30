#pragma once

#include <container/seadBuffer.h>
#include <heap/seadDisposer.h>
#include <nn/font/font_Font.h>
#include <prim/seadSafeString.h>
#include "eui/euiSharcArchive.h"

namespace nn::font {
class ResFont;
}

namespace eui {

class ScalableFontMgr;

class FontMgr {
    SEAD_SINGLETON_DISPOSER(FontMgr)
    FontMgr() = default;
    virtual ~FontMgr() = default;

public:
    /// @param names  The names of the fonts that are used by the messages.
    void initialize(sead::Heap* heap, void* archive, u32 archive_size,
                    const sead::Buffer<const char*>& names, ScalableFontMgr* scalable_font_mgr);

    const nn::font::Font* tryGetFont(const sead::SafeString& name) const;
    nn::font::Font* getFontByMessageIndex(u32 idx);
    const nn::font::Font* getFontByMessageIndex(u32 idx) const;
    void setRubyFont(const sead::SafeString& name);

    const nn::font::Font* getRubyFont() const { return mRubyFont; }
    ScalableFontMgr* getScalableFontMgr() const { return mScalableFontMgr; }

private:
    /* 0x28 */ SharcArchive mArchive;
    /* 0x30 */ sead::Buffer<nn::font::ResFont> mFonts;
    /* 0x40 */ sead::Buffer<nn::font::Font*> mMessageFonts;
    /* 0x50 */ const nn::font::Font* mRubyFont = nullptr;
    /* 0x58 */ ScalableFontMgr* mScalableFontMgr = nullptr;
};
static_assert(sizeof(FontMgr) == 0x60);

}  // namespace eui
