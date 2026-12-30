#include "eui/euiSharcArchive.h"
#include <resource/seadResourceMgr.h>

namespace eui {

SharcArchive::SharcArchive() = default;

SharcArchive::~SharcArchive() {
    finalize();
}

void SharcArchive::finalize() {
    if (mResource) {
        sead::ResourceMgr::instance()->unload(mResource);
        mResource = nullptr;
    }
}

void SharcArchive::initialize(sead::Heap* heap, void* data, u32 size) {
    sead::ResourceMgr::CreateArg arg;
    sead::DirectResourceFactory<sead::SharcArchiveRes> factory;
    arg.buffer = static_cast<u8*>(data);
    arg.file_size = size;
    arg.buffer_size = size;
    arg.factory = &factory;
    arg.heap = heap;
    mResource =
        sead::DynamicCast<sead::SharcArchiveRes>(sead::ResourceMgr::instance()->create(arg));
}

void SharcArchive::startFileReader(FileReader* reader) const {
    reader->mIndex = -1;
    reader->setArchive_(mResource);
    reader->mDevice.tryOpenDirectory(&reader->mHandle, "");
}

SharcArchive::FileReader::~FileReader() {
    if (getArchive_())
        mDevice.tryCloseDirectory(&mHandle);
}

bool SharcArchive::FileReader::readNext() {
    u32 count = 0;
    mDevice.tryReadDirectory(&count, &mHandle, &mEntry, 1);
    if (count != 1)
        return false;
    ++mIndex;
    return true;
}

}  // namespace eui
