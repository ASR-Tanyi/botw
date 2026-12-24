#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// Links to the actors that have been noticed by an enemy or an NPC.
class NoticedActorLinks {
public:
    /// Iterates over the actors that have one of the specified flags.
    class Iterator {
    public:
        Iterator(NoticedActorLinks* links, u16 flags) : mLinks(links), mFlags(flags) { findNext(); }

        bool isEnd() const { return mIndex == -1; }
        ksys::act::BaseProcLink& operator*() const { return mLinks->mEntries[mIndex].link; }
        Iterator& operator++() {
            ++mIndex;
            findNext();
            return *this;
        }

    private:
        void findNext() {
            for (; mIndex < mLinks->mEntries.size(); ++mIndex) {
                const auto& entry = mLinks->mEntries(mIndex);
                if (entry.link.hasProcInCalcState() && entry.hasFlags(mFlags))
                    return;
            }
            mIndex = -1;
        }

        NoticedActorLinks* mLinks;
        u32 mFlags;
        s32 mIndex = 0;
    };

    Iterator iterate(u16 flags) { return {this, flags}; }

    void clear();
    /// Must be called every frame. Removes actors that are too far away.
    void update();

    /// Adds flags to an actor.
    /// @return false if there is no space for the actor.
    bool addFlags(ksys::act::Actor* noticed_actor, u16 flags);
    bool addFlags(const ksys::act::BaseProcLink& link, u16 flags);
    /// Removes flags from an actor. The actor is removed if it has no flags left.
    /// @return false if the actor does not have any of the flags.
    bool removeFlags(const ksys::act::BaseProcLink& link, u16 flags);
    void removeFlagsFromAll(u16 flags);

    /// Checks whether an actor has been noticed and has one of the specified flags.
    /// @param ignore_new Ignore flags that have been added since the last update.
    bool hasLinkWithFlags(const ksys::act::BaseProcLink& link, u16 flags, bool ignore_new);
    bool hasNoLinkWithFlags(u16 flags);
    /// Finds the actor with one of the specified flags that is the closest to a position.
    ksys::act::BaseProcLink* findNearestLink(u16 flags, const sead::Vector3f& pos);

private:
    struct Entry {
        bool hasFlags(u16 mask) const {
            const u16 masked = flags & mask;
            return masked != 0;
        }

        void clear() {
            link.reset();
            flags = 0;
            is_new = false;
        }

        void removeFlags(u16 mask) {
            flags &= ~mask;
            if (flags == 0) {
                link.reset();
                is_new = false;
            }
        }

        void addFlags(ksys::act::Actor* actor, u16 mask);
        void addFlags(const ksys::act::BaseProcLink& other, u16 mask);

        ksys::act::BaseProcLink link;
        u16 flags = 0;
        bool is_new = false;
    };
    KSYS_CHECK_SIZE_NX150(Entry, 0x18);

    ksys::act::Actor* mActor;
    sead::SafeArray<Entry, 6> mEntries;
};
KSYS_CHECK_SIZE_NX150(NoticedActorLinks, 0x98);

}  // namespace uking::act
