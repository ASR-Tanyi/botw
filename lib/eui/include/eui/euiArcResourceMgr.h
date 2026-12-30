#pragma once

#include <container/seadOffsetList.h>
#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>

namespace nn::gfx {
class ResTextureFile;
}

namespace sead {
class Heap;
}

namespace eui {

/// Manages the archives that contain the layouts.
class ArcResourceMgr {
public:
    class ArcResource : public sead::IDisposer {
    public:
        ArcResource(ArcResourceMgr* mgr, const sead::SafeString& name, void* data);
        ~ArcResource() override;

        const sead::SafeString& getName() const { return mName; }
        void* getData() const { return mData; }
        nn::gfx::ResTextureFile* getTextureFile() const { return mTextureFile; }

        static constexpr size_t getListNodeOffset() { return offsetof(ArcResource, mListNode); }

    private:
        /* 0x20 */ sead::ListNode mListNode;
        /* 0x30 */ ArcResourceMgr* mMgr;
        /* 0x38 */ sead::FixedSafeString<64> mName;
        /* 0x90 */ void* mData;
        /* 0x98 */ nn::gfx::ResTextureFile* mTextureFile = nullptr;
    };
    static_assert(sizeof(ArcResource) == 0xa0);

    ArcResourceMgr();
    virtual ~ArcResourceMgr();

    virtual void loadArchivesInDirectory(sead::Heap* heap, const sead::SafeString& path);
    virtual void loadArchive(sead::Heap* heap, const sead::SafeString& path);
    virtual void* findArchiveData(const sead::SafeString& name) const;
    virtual void unloadAllArchives();
    virtual void addArchiveToList(ArcResource* resource);
    virtual void eraseArchiveFromList(ArcResource* resource);
    virtual ArcResource* findArcResource(const sead::SafeString& name) const;

    static void finalizeInitializedShaderResource(void* archive);

private:
    class OneTimeBinaryResourceFactory;

    sead::OffsetList<ArcResource> mResources;
};
static_assert(sizeof(ArcResourceMgr) == 0x20);

}  // namespace eui
