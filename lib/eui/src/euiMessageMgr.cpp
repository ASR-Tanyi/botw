#include "eui/euiMessageMgr.h"

namespace eui {

SEAD_SINGLETON_DISPOSER_IMPL(MessageMgr)

MessageMgr::MessageMgr() {
    mArchives.initOffset(Archive::getListNodeOffset());
}

MessageMgr::~MessageMgr() = default;

// NON_MATCHING: redundant loads of Color4u8::cWhite
void MessageMgr::initialize(sead::Heap* heap, u32 num_gradation_colors) {
    mGradationColors.tryAllocBuffer(num_gradation_colors, heap);
}

void MessageMgr::loadArchive(sead::Heap* heap, void* data, u32 size) {
    auto* archive = new (heap) Archive(this, heap);
    archive->load(heap, data, size);
    mArchives.pushFront(archive);
}

void MessageMgr::unloadArchive(void* data) {
    for (auto& archive : mArchives.robustRange()) {
        if (archive.getData() == data) {
            archive.unload();
            mArchives.erase(&archive);
            delete &archive;
            return;
        }
    }
}

inline MessageSet* MessageMgr::Archive::findMessageSet(const sead::SafeString& path) const {
    const s32 idx = mArchive.getResource()->convertPathToEntryID(path);
    if (idx < 0)
        return nullptr;
    return const_cast<MessageSet*>(&mMessageSets[idx]);
}

MessageSet* MessageMgr::getMessageSet(const sead::SafeString& name) const {
    sead::FixedSafeString<256> path;
    path.format("%s.msbt", name.cstr());
    for (auto& archive : mArchives) {
        auto* message_set = archive.findMessageSet(path);
        if (message_set)
            return message_set;
    }
    return nullptr;
}

MessageSet* MessageMgr::getLayoutMessageSet(const sead::SafeString& name) const {
    sead::FixedSafeString<256> path;
    path.format("LayoutMsg/%s.msbt", name.cstr());
    for (auto& archive : mArchives) {
        auto* message_set = archive.findMessageSet(path);
        if (message_set)
            return message_set;
    }
    return nullptr;
}

void MessageMgr::setGradationColor(u32 idx, sead::Color4u8 top, sead::Color4u8 bottom) {
    auto& color = mGradationColors[idx];
    color.top = top;
    color.bottom = bottom;
}

void MessageMgr::dumpLastGotMessageSetInfo() {}

inline void MessageMgr::removeArchive_(Archive* archive) {
    if (archive->isLinked())
        mArchives.erase(archive);
}

MessageMgr::Archive::~Archive() {
    mMgr->removeArchive_(this);
}

void MessageMgr::Archive::load(sead::Heap* heap, void* data, u32 size) {
    mData = data;
    mArchive.initialize(heap, data, size);
    mMessageSets.tryAllocBuffer(mArchive.getFileNum(), heap);

    SharcArchive::FileReader reader;
    mArchive.startFileReader(&reader);
    while (reader.readNext()) {
        if (reader.getFileName().findIndex(".msbt") >= 0)
            mMessageSets[reader.getIndex()].initialize(reader.getFile(), heap);
    }
}

void MessageMgr::Archive::unload() {
    for (auto& message_set : mMessageSets) {
        if (message_set.isInitialized())
            message_set.finalize();
    }
    mMessageSets.freeBuffer();
    mArchive.finalize();
}

}  // namespace eui
