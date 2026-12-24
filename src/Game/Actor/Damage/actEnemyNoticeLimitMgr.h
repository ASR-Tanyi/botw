#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include "Game/Actor/actTimer.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Thread/SpinLock.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// Limits the number of enemies that can fight the player at the same time and the number of
/// attacks.
class EnemyNoticeLimitMgr {
public:
    struct Entry {
        Entry() = default;
        Entry& operator=(const Entry& other) {
            link = other.link;
            distance = other.distance;
            is_visible = other.is_visible;
            return *this;
        }

        /* 0x00 */ ksys::act::BaseProcLink link;
        /// Distance to the player
        /* 0x10 */ f32 distance = 0.0f;
        /* 0x14 */ bool is_visible = false;
    };
    KSYS_CHECK_SIZE_NX150(Entry, 0x18);

    void update();

    /// Starts the attack interval timer if it is not running.
    /// @param interval Number of frames until the next attack is permitted
    bool tryStartAttackInterval(ksys::act::Actor* actor, s32 interval);
    bool isAttackPermitted(ksys::act::Actor* actor) const;

    /// Adds an enemy to the list of the closest enemies.
    /// @param limit The enemy is only added if less than this number of enemies are closer.
    bool tryAdd(const Entry& entry, s32 limit);
    bool contains(ksys::act::Actor* actor) const;
    s32 getNumActiveEntries() const { return mNumActiveEntries; }
    bool remove(ksys::act::Actor* actor);

    /// Only one actor can own the slot.
    bool tryClaimSlot(ksys::act::Actor* actor);
    void releaseSlot(ksys::act::Actor* actor);

private:
    /// Sorted by distance.
    /* 0x00 */ sead::SafeArray<Entry, 8> mEntries;
    /* 0xc0 */ SimpleTimer mAttackIntervalTimer;
    /* 0xc4 */ s32 mSlotOwnerId = -1;
    /* 0xc8 */ s32 mNumActiveEntries = 0;
    /* 0xcc */ ksys::util::SpinLock mLock;
    /* 0xd0 */ ksys::util::SpinLock mSlotLock;
};
KSYS_CHECK_SIZE_NX150(EnemyNoticeLimitMgr, 0xd8);

}  // namespace uking::act
