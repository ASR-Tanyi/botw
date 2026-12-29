#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>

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

// FIXME: figure out what this is.
struct SoundMgrUnk58 {
    // 0x0000007101055110
    void onEventStart(const sead::SafeString& event_name);
};

// TODO: incomplete
class SoundMgr {
    SEAD_SINGLETON_DISPOSER(SoundMgr)
    SoundMgr();
    virtual ~SoundMgr();

public:
    MusicMgrMaybe* getMusicMgr() const { return mMusicMgr; }
    SoundMgrUnk58* get58() const { return _58; }

private:
    /* 0x28 */ void* _28;
    /* 0x30 */ MusicMgrMaybe* mMusicMgr;
    /* 0x38 */ u8 _38[0x58 - 0x38];
    /* 0x58 */ SoundMgrUnk58* _58;
};

}  // namespace ksys::snd
