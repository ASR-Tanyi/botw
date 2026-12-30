#pragma once

// TODO: move this to sead.

#include <basis/seadTypes.h>

struct LMS_MessageBinary;

namespace sead {

class Heap;

/// Provides access to a message file (msbt).
class MessageSetBase {
public:
    MessageSetBase() = default;
    virtual ~MessageSetBase();

    /// @param data  The file. It must not be freed before the message set.
    bool initialize(void* data, Heap* heap);
    void finalize();

    bool isInitialized() const { return mMessage != nullptr; }
    s32 getTextNum() const { return mTextNum; }

protected:
    /// @return the size in bytes.
    s32 calcTextSizeByIndex(s32 idx) const;

    static void* allocForLibms_(size_t size);
    static void freeForLibms_(void* ptr);

    LMS_MessageBinary* mMessage = nullptr;
    s32 mTextNum = 0;

    static Heap* sHeap;
};
static_assert(sizeof(MessageSetBase) == 0x18);

template <typename T>
class MessageSet : public MessageSetBase {
public:
    /// Tags are embedded in messages.
    struct TagInfo {
        const void* getParams() const { return this + 1; }

        u16 code;
        u16 group;
        u16 type;
        /// The size of the parameters in bytes. The parameters come after this structure.
        u16 param_size;
    };

protected:
    const T* getText_(s32 idx) const;
    s32 calcTextLength_(s32 idx) const { return calcTextSizeByIndex(idx) / sizeof(T); }
};

}  // namespace sead
