#include "eui/euiFontMgr.h"
#include <gfx/seadGraphics.h>
#include <nn/font/font_ResFont.h>
#include "eui/euiScalableFontMgr.h"
#include "eui/euiUtil.h"

namespace eui {

SEAD_SINGLETON_DISPOSER_IMPL(FontMgr)

void FontMgr::initialize(sead::Heap* heap, void* archive, u32 archive_size,
                         const sead::Buffer<const char*>& names,
                         ScalableFontMgr* scalable_font_mgr) {
    mScalableFontMgr = scalable_font_mgr;

    if (archive) {
        mArchive.initialize(heap, archive, archive_size);
        const s32 num_fonts = mArchive.getFileNum();
        if (num_fonts > 0)
            mFonts.tryAllocBuffer(num_fonts, heap);
    }

    if (names.size() > 0) {
        mMessageFonts.tryAllocBuffer(names.size(), heap);
        mMessageFonts.fill(nullptr);
    }

    if (mArchive.getResource()) {
        sead::Graphics::instance()->lockDrawContext();

        {
            SharcArchive::FileReader reader;
            mArchive.startFileReader(&reader);
            while (reader.readNext()) {
                mFonts[reader.getIndex()].SetResource(GetGfxDevice(), reader.getFile());
                mFonts[reader.getIndex()].RegisterTextureViewToDescriptorPool(
                    RegisterSlotForTexture, nullptr);

                for (auto it = names.begin(), end = names.end(); it != end; ++it) {
                    if (reader.getFileName() == *it) {
                        mMessageFonts[it.getIndex()] = &mFonts[reader.getIndex()];
                        break;
                    }
                }
            }
        }
        sead::Graphics::instance()->unlockDrawContext();
    }

    if (mScalableFontMgr) {
        for (auto it = names.begin(), end = names.end(); it != end; ++it) {
            if (auto* font = mScalableFontMgr->getFont(*it))
                mMessageFonts[it.getIndex()] = const_cast<nn::font::Font*>(font);
        }
    }
}

const nn::font::Font* FontMgr::tryGetFont(const sead::SafeString& name) const {
    if (mArchive.getResource()) {
        const s32 idx = mArchive.getResource()->convertPathToEntryID(name);
        if (idx >= 0)
            return &mFonts[idx];
    }
    if (mScalableFontMgr)
        return mScalableFontMgr->getFont(name);
    return nullptr;
}

const nn::font::Font* FontMgr::getFontByMessageIndex(u32 idx) const {
    return mMessageFonts[idx];
}

nn::font::Font* FontMgr::getFontByMessageIndex(u32 idx) {
    return mMessageFonts[idx];
}

void FontMgr::setRubyFont(const sead::SafeString& name) {
    mRubyFont = tryGetFont(name);
}

}  // namespace eui
