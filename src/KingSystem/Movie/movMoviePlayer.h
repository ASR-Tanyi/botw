#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys {

// TODO: incomplete
class MoviePlayer {
    SEAD_SINGLETON_DISPOSER(MoviePlayer)
    MoviePlayer();
    virtual ~MoviePlayer();

public:
    // 0x00000071010b9a0c
    void play(const sead::SafeString& path);
    // 0x00000071010b9c04
    void stop();
    // 0x00000071010b9c84
    bool isFinished() const;

    bool isPlaying() const { return mIsPlaying; }
    s32 getFrameCount() const { return mFrameCount; }

private:
    /* 0x028 */ u8 _28[0x31 - 0x28];
    /* 0x031 */ bool mIsPlaying;
    /* 0x032 */ u8 _32[0x3d8 - 0x32];
    /* 0x3d8 */ s32 mFrameCount;
};

}  // namespace ksys
