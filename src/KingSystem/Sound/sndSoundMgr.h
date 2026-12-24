#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>

namespace ksys::snd {

class BgmGroup;

// TODO: incomplete
struct MusicMgrMaybe {
    void* _0;
    void* _8;
    void* _10;
    void* _18;
    u8 _20[0x48 - 0x20];
    /// Depends on the current stage.
    BgmGroup* bgm_group;
    u8 _50[0x78 - 0x50];
    void* _78;
};

// TODO: incomplete
class SoundMgr {
    SEAD_SINGLETON_DISPOSER(SoundMgr)
    SoundMgr();
    virtual ~SoundMgr();

public:
    MusicMgrMaybe* getMusicMgr() const { return mMusicMgr; }

private:
    /* 0x28 */ void* _28;
    /* 0x30 */ MusicMgrMaybe* mMusicMgr;
};

}  // namespace ksys::snd
