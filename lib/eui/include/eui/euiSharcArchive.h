#pragma once

#include <filedevice/seadArchiveFileDevice.h>
#include <resource/seadSharcArchiveRes.h>

namespace sead {
class Heap;
}

namespace eui {

/// An archive whose files can be enumerated.
class SharcArchive {
public:
    class FileReader {
    public:
        FileReader() : mDevice(nullptr) {}
        ~FileReader();

        /// @return false if there are no more files.
        bool readNext();

        s32 getIndex() const { return mIndex; }
        const sead::SafeString& getFileName() const { return mEntry.name; }
        void* getFile() const {
            return const_cast<void*>(getArchive_()->getFileFast(mIndex, nullptr));
        }

    private:
        friend class SharcArchive;

        // TODO: ArchiveFileDevice should have these functions.
        struct Device : sead::ArchiveFileDevice {
            using ArchiveFileDevice::mArchive;
        };
        sead::ArchiveRes* getArchive_() const {
            return static_cast<const Device&>(mDevice).mArchive;
        }
        void setArchive_(sead::ArchiveRes* res) { static_cast<Device&>(mDevice).mArchive = res; }

        /* 0x00 */ sead::ArchiveFileDevice mDevice;
        /* 0x88 */ s32 mIndex = -1;
        /* 0x90 */ sead::DirectoryHandle mHandle;
        /* 0xc8 */ sead::DirectoryEntry mEntry;
    };

    SharcArchive();
    ~SharcArchive();

    void initialize(sead::Heap* heap, void* data, u32 size);
    void finalize();
    void startFileReader(FileReader* reader) const;

    sead::SharcArchiveRes* getResource() const { return mResource; }
    s32 getFileNum() const {
        // TODO: SharcArchiveRes should have this function.
        struct Resource : sead::SharcArchiveRes {
            using SharcArchiveRes::mFATEntrys;
        };
        return static_cast<const Resource*>(mResource)->mFATEntrys.size();
    }

private:
    sead::SharcArchiveRes* mResource = nullptr;
};

}  // namespace eui
