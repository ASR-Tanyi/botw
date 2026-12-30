#include "lms_Internal.h"

namespace {

struct MemFuncs {
    LMS_AllocFunc alloc;
    LMS_FreeFunc free;
};

MemFuncs sMemFuncs;

}  // namespace

extern "C" {

void LMS_SetMemFuncs(LMS_AllocFunc alloc, LMS_FreeFunc free) {
    sMemFuncs.alloc = alloc;
    sMemFuncs.free = free;
}

void* LMSi_Malloc(size_t size) {
    return sMemFuncs.alloc(size);
}

void LMSi_Free(void* ptr) {
    sMemFuncs.free(ptr);
}

int LMSi_MemCmp(const char* a, const char* b, int size) {
    for (int i = 0; i < size; ++i) {
        if (a[i] != b[i])
            return 0;
    }
    return 1;
}
}
