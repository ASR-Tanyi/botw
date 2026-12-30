#pragma once

#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include <resource/seadResource.h>

namespace ksys::phys {

class ClothResource : public sead::DirectResource {
public:
    ClothResource();
    ~ClothResource() override;

    // TODO: rename
    // 0x000000710121cea0
    s32 getTypeMaybe() const;
    void setSetupFilePath(const sead::SafeString& path) { mSetupFilePath.copy(path); }

    void doCreate_(u8* buffer, u32 bufferSize, sead::Heap* heap) override;

private:
    void* _20{};
    int _28{};
    void* _30{};
    int _38{};
    void* _40{};
    sead::BitFlag8 _48{};
    sead::FixedSafeString<128> mSetupFilePath;
};

}  // namespace ksys::phys
