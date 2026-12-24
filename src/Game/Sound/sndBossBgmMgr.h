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

/// Controls the music for minibosses based on the state of the closest or most recent boss.
// TODO: incomplete
class BossBgmMgr {
public:
    enum class BossType : s32 {
        _0 = 0,
        _1 = 1,
        _2 = 2,
        _3 = 3,
        _4 = 4,
        _5 = 5,
    };

    BossBgmMgr();
    ~BossBgmMgr();

    void reset();
    void calc();

    void registerActor(ksys::act::Actor* actor, const BossType& type);
    void unregisterActor(ksys::act::Actor* actor);
    void setDamageState(ksys::act::Actor* actor, s32 damage, bool is_large_damage, bool is_dead,
                        s32 die_type);

private:
    struct Entry {
        Entry() { link.reset(); }

        void reset() {
            link.reset();
            actor_id = -1;
            type = BossType::_0;
            die_type = 0;
            damage = 0;
            order = 0;
            is_large_damage = false;
            is_dead = false;
            unregistered = false;
        }

        ksys::act::BaseProcLink link;
        BossType type = BossType::_0;
        s32 die_type = 0;
        u32 actor_id = -1;
        s32 damage = 0;
        /// Larger for actors that were registered later.
        s32 order = 0;
        bool is_large_damage = false;
        bool is_dead = false;
        bool unregistered = false;
    };
    KSYS_CHECK_SIZE_NX150(Entry, 0x28);

    s32 findEntryIndex(ksys::act::Actor* actor) const;

    /* 0x00 */ sead::SafeArray<Entry, 4> mEntries;
    /* 0xa0 */ ksys::util::SpinLock mLock;
    /* 0xa4 */ s32 mLastOrder = 0;
};
KSYS_CHECK_SIZE_NX150(BossBgmMgr, 0xa8);

}  // namespace uking
