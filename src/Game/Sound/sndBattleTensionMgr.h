#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Thread/SpinLock.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking {

/// Keeps track of the enemies that affect the tension of the battle music.
// TODO: incomplete
class BattleTensionMgr {
public:
    BattleTensionMgr();
    ~BattleTensionMgr();

    void reset();
    void calc();

    void addActor(ksys::act::Actor* actor);
    void releaseActor(ksys::act::Actor* actor);

private:
    struct Entry {
        void reset() {
            link.reset();
            release_timer = 0.0;
            _14 = -1;
            released = false;
        }

        ksys::act::BaseProcLink link;
        /// Used for keeping released actors for a short time.
        f32 release_timer = 0.0;
        s32 _14 = -1;
        bool released = false;
    };
    KSYS_CHECK_SIZE_NX150(Entry, 0x20);

    /* 0x000 */ sead::SafeArray<Entry, 32> mEntries;
    /* 0x400 */ s32 _400;
    /* 0x404 */ s32 _404;
    /* 0x408 */ s32 _408;
    /* 0x40c */ s32 _40c = 0;
    /* 0x410 */ s32 _410;
    /* 0x414 */ s32 _414;
    /* 0x418 */ s32 _418;
    /* 0x41c */ ksys::util::SpinLock mLock;
    /* 0x420 */ bool _420 = false;
    /* 0x421 */ bool _421 = false;
    /* 0x422 */ bool _422 = false;
    /* 0x423 */ bool _423 = false;
};
KSYS_CHECK_SIZE_NX150(BattleTensionMgr, 0x428);

}  // namespace uking
