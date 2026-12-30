#include <heap/seadHeap.h>
#include <libms.h>
#include <message/seadMessageSet.h>

namespace sead {

Heap* MessageSetBase::sHeap;

MessageSetBase::~MessageSetBase() = default;

bool MessageSetBase::initialize(void* data, Heap* heap) {
    sHeap = heap;
    LMS_SetMemFuncs(allocForLibms_, freeForLibms_);

    mMessage = LMS_InitMessage(data);
    const s32 text_num = LMS_GetTextNum(mMessage);
    if (text_num >= 0) {
        mTextNum = text_num;
    } else {
        LMS_CloseMessage(mMessage);
        mMessage = nullptr;
        mTextNum = 0;
    }

    LMS_SetMemFuncs(nullptr, nullptr);
    sHeap = nullptr;
    return text_num >= 0;
}

void* MessageSetBase::allocForLibms_(size_t size) {
    return new (sHeap) u8[size];
}

void MessageSetBase::freeForLibms_(void* ptr) {
    if (ptr)
        delete[] static_cast<u8*>(ptr);
}

void MessageSetBase::finalize() {
    LMS_SetMemFuncs(nullptr, freeForLibms_);
    LMS_CloseMessage(mMessage);
    mMessage = nullptr;
    mTextNum = 0;
    LMS_SetMemFuncs(nullptr, nullptr);
}

s32 MessageSetBase::calcTextSizeByIndex(s32 idx) const {
    if (u32(mTextNum) <= u32(idx))
        return 0;
    return LMS_GetTextSize(mMessage, idx);
}

}  // namespace sead
