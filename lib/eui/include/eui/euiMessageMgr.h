#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadOffsetList.h>
#include <gfx/seadColor.h>
#include <heap/seadDisposer.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "eui/euiMessageSet.h"
#include "eui/euiSharcArchive.h"

namespace eui {

/// Provides access to message files.
class MessageMgr {
    SEAD_SINGLETON_DISPOSER(MessageMgr)
    SEAD_RTTI_BASE(MessageMgr)
    MessageMgr();
    virtual ~MessageMgr();

public:
    struct GradationColor {
        sead::Color4u8 top = sead::Color4u8::cWhite;
        sead::Color4u8 bottom = sead::Color4u8::cWhite;
    };

    void initialize(sead::Heap* heap, u32 num_gradation_colors);

    /// @param data  A sarc archive that contains message files.
    virtual void loadArchive(sead::Heap* heap, void* data, u32 size);
    virtual void unloadArchive(void* data);

    /// @return null if there is no such file.
    MessageSet* getMessageSet(const sead::SafeString& name) const;
    MessageSet* getLayoutMessageSet(const sead::SafeString& name) const;

    void setGradationColor(u32 idx, sead::Color4u8 top, sead::Color4u8 bottom);
    const GradationColor& getGradationColor(u32 idx) const { return mGradationColors[idx]; }

    bool isRubyEnabled() const { return mIsRubyEnabled; }

    void dumpLastGotMessageSetInfo();

private:
    class Archive : public sead::IDisposer {
    public:
        Archive(MessageMgr* mgr, sead::Heap* heap)
            : IDisposer(heap, HeapNullOption::UseSpecifiedOrContainHeap), mMgr(mgr) {}
        ~Archive() override;
        SEAD_RTTI_BASE(Archive)

        virtual void load(sead::Heap* heap, void* data, u32 size);
        virtual void unload();

        const void* getData() const { return mData; }
        bool isLinked() const { return mListNode.isLinked(); }
        MessageSet* findMessageSet(const sead::SafeString& path) const;

        static constexpr size_t getListNodeOffset() { return offsetof(Archive, mListNode); }

    private:
        /* 0x20 */ sead::ListNode mListNode;
        /* 0x30 */ SharcArchive mArchive;
        /* 0x38 */ sead::Buffer<MessageSet> mMessageSets;
        /* 0x48 */ MessageMgr* mMgr;
        /* 0x50 */ void* mData = nullptr;
    };
    static_assert(sizeof(Archive) == 0x58);

    void removeArchive_(Archive* archive);

    /* 0x28 */ sead::OffsetList<Archive> mArchives;
    /* 0x40 */ sead::Buffer<GradationColor> mGradationColors;
    /* 0x50 */ bool mIsRubyEnabled = true;
};
static_assert(sizeof(MessageMgr) == 0x58);

}  // namespace eui
