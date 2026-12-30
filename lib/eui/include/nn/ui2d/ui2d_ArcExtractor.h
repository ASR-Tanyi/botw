/**
 * @file ui2d_ArcExtractor.h
 * @brief Reads the archives (sarc) that contain layouts.
 */

#pragma once

#include <basis/seadTypes.h>

namespace nn::ui2d {

struct ArcFileInfo {
    s32 startOffset;
    s32 length;
};

class ArcExtractor {
public:
    explicit ArcExtractor(const void* archive);
    ~ArcExtractor();

    /// @return whether the archive is valid.
    bool PrepareArchive(const void* archive);
    static void Unrelocate(const void* archive);

    s32 GetFileCount() const;
    void* GetFileFast(ArcFileInfo* info, s32 entry_id);
    /// @return -1 if there is no such file.
    s32 ConvertPathToEntryId(const char* path) const;

    const void* GetArchive() const { return m_pArchive; }

private:
    /* 0x00 */ const void* m_pArchive;
    u8 _8[0x30];
};
static_assert(sizeof(ArcExtractor) == 0x38);

}  // namespace nn::ui2d
