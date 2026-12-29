#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>

namespace ksys::snd {

// TODO: incomplete
// FIXME: the name of this class is a guess.
class EquipSoundMgr {
public:
    virtual ~EquipSoundMgr();

private:
    SEAD_SINGLETON_DISPOSER(EquipSoundMgr)
    EquipSoundMgr();

public:
    // 0x000000710103b450
    void setHeadMaterial(const sead::SafeString& material);
    // 0x000000710103b458
    void setUpperMaterial(const sead::SafeString& material);
    // 0x000000710103b460
    void setLowerMaterial(const sead::SafeString& material);
};

}  // namespace ksys::snd
