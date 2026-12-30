#pragma once

#include <aal/aalAssetInfo.h>
#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <heap/seadDisposer.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadEnum.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace ksys::snd {

class BgmGroup;

/// Holds the sound resources (bars) of an SLink user.
// TODO: incomplete
class SoundResHandle : public aal::IAssetInfoReadable {
public:
    SoundResHandle() = default;
    // 0x0000007101056cac
    bool readAssetInfo(aal::AssetInfo* info, const sead::SafeString& name) const override;
    // 0x0000007101056bc8
    ~SoundResHandle() override;

    // 0x0000007101057258
    bool finishLoad(const sead::SafeString& user, void* x);

    bool isLoaded() const { return mFlags.isOn(1); }

private:
    sead::Buffer<res::Handle> mHandles;
    sead::BitFlag8 mFlags;
};
KSYS_CHECK_SIZE_NX150(SoundResHandle, 0x20);

// FIXME: figure out what this is.
class SoundResMgrUnk828 {
public:
    // 0x000000710105c96c
    void sub_710105C96C(const sead::SafeString& event_name);

private:
    u8 _0[0x10];
};

// TODO: incomplete
class SoundResourceMgr {
public:
    // 0x0000007101058c44
    bool loadBars(const sead::SafeString& user, SoundResHandle* handle, sead::Heap* heap, bool a4,
                  bool a5, res::Handle* pack_handle);

    SoundResMgrUnk828& get828() { return _828; }
    void* getAssetInfoReader() { return _28; }

private:
    u8 _0[0x28];
    // This is an aal::IAssetInfoReadable.
    u8 _28[0x800];
    SoundResMgrUnk828 _828;
};

/// Loads the sounds of timeline events.
// TODO: incomplete
class EventSoundLoader {
public:
    // 0x000000710105b0c8
    void load(const sead::SafeString& event_name, res::Handle* pack_handle, void* x);
    // 0x000000710105b224
    bool finishLoad(const sead::SafeString& event_name);

private:
    u8 _0[0x40];
};

// FIXME: figure out what this is.
struct SoundMgrUnk98 {
    void loadEventSound(const sead::SafeString& event_name, res::Handle* pack_handle) {
        event_sound_loader.load(event_name, pack_handle, nullptr);
    }

    u8 _0[0x5e0];
    EventSoundLoader event_sound_loader;
};

/// Keeps track of the music that is used by events.
// TODO: incomplete
class EventBgmMgr {
public:
    // 0x000000710100754c
    bool load(const sead::SafeString& name);
    // 0x0000007101007818
    bool finishLoad(const sead::SafeString& name);
    // 0x000000710100787c
    void unload(const sead::SafeString& name);
};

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
    EventBgmMgr* event_bgm_mgr;
};

/// Balances the sound of the fires around the listener.
// TODO: incomplete
class FireSoundMgr {
public:
    /// The sound is only heard if the radius is large enough.
    // 0x00000071010336f8
    void addFire(const sead::Vector3f& pos, f32 radius);
};

// FIXME: figure out what this is.
struct SoundMgrUnk38 {
    void* _0;
    void* _8;
    FireSoundMgr* fire_sound_mgr;
};

// FIXME: figure out what this is.
struct SoundMgrUnkA8 {
    u8 _0[0x4a72];
    /// Sounds are stopped if this is not zero.
    u16 _4a72;
};

/// Plays the voices that correspond to messages.
// FIXME: figure out what this is.
struct SoundMgrUnk48 {
    // 0x000000710105598c
    void sub_710105598C(const sead::SafeString& file, const sead::SafeString& label, s32 page,
                        act::Actor* actor);
    // 0x0000007101055b44
    void sub_7101055B44();
    // 0x0000007101055ca8
    void sub_7101055CA8(const sead::SafeString& file, const sead::SafeString& label, s32 page);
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
    // The name is unofficial.
    SEAD_ENUM(FadeType, _0, _1, _2, _3, _4, _5, _6)
    /// What has requested a fade.
    SEAD_ENUM(FadeSource, Fade, FadeDemo)

    // 0x00000071011fc0c0
    void fadeOut(FadeType type, FadeSource source);
    // 0x00000071011fc17c
    void fadeIn(FadeType type, FadeSource source);
    // 0x00000071011fc288
    void sub_71011FC288();

    MusicMgrMaybe* getMusicMgr() const { return mMusicMgr; }
    FireSoundMgr* getFireSoundMgr() const { return _38 ? _38->fire_sound_mgr : nullptr; }
    SoundMgrUnk48* get48() const { return _48; }
    SoundMgrUnk58* get58() const { return _58; }
    SoundResourceMgr* getResourceMgr() const { return mResourceMgr; }
    SoundMgrUnk98* get98() const { return _98; }
    // TODO: rename
    bool isStoppedMaybe() const { return _a8 && _a8->_4a72 != 0; }

private:
    /* 0x28 */ void* _28;
    /* 0x30 */ MusicMgrMaybe* mMusicMgr;
    /* 0x38 */ SoundMgrUnk38* _38;
    /* 0x40 */ void* _40;
    /* 0x48 */ SoundMgrUnk48* _48;
    /* 0x50 */ void* _50;
    /* 0x58 */ SoundMgrUnk58* _58;
    /* 0x60 */ SoundResourceMgr* mResourceMgr;
    /* 0x68 */ u8 _68[0x98 - 0x68];
    /* 0x98 */ SoundMgrUnk98* _98;
    /* 0xa0 */ void* _a0;
    /* 0xa8 */ SoundMgrUnkA8* _a8;
};

}  // namespace ksys::snd
