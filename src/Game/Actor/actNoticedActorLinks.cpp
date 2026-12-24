#include "Game/Actor/actNoticedActorLinks.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectEnemy.h"

namespace uking::act {

void NoticedActorLinks::clear() {
    for (auto& entry : mEntries)
        entry.clear();
}

inline void NoticedActorLinks::Entry::addFlags(ksys::act::Actor* actor, u16 mask) {
    if (link.hasProcById(actor)) {
        if (!(flags & mask)) {
            is_new = true;
            flags |= mask;
        }
    } else {
        link.acquire(actor, false);
        flags = mask;
        is_new = true;
    }
}

inline void NoticedActorLinks::Entry::addFlags(const ksys::act::BaseProcLink& other, u16 mask) {
    if (link == other) {
        if (!(flags & mask)) {
            is_new = true;
            flags |= mask;
        }
    } else {
        link = other;
        flags = mask;
        is_new = true;
    }
}

// NON_MATCHING: addresses of the entry fields
bool NoticedActorLinks::addFlags(ksys::act::Actor* noticed_actor, u16 flags) {
    for (s32 i = 0; i < mEntries.size(); ++i) {
        auto& entry = mEntries.mBuffer[i];
        if (entry.link.hasProcById(noticed_actor) && entry.flags != 0) {
            entry.addFlags(noticed_actor, flags);
            return true;
        }
    }

    for (s32 i = 0; i < mEntries.size(); ++i) {
        auto& entry = mEntries.mBuffer[i];
        if (!entry.link.hasProcInCalcState()) {
            entry.addFlags(noticed_actor, flags);
            return true;
        }
    }
    return false;
}

// NON_MATCHING: addresses of the entry fields
bool NoticedActorLinks::addFlags(const ksys::act::BaseProcLink& link, u16 flags) {
    for (s32 i = 0; i < mEntries.size(); ++i) {
        auto& entry = mEntries.mBuffer[i];
        if (entry.link == link && entry.flags != 0) {
            entry.addFlags(link, flags);
            return true;
        }
    }

    for (s32 i = 0; i < mEntries.size(); ++i) {
        auto& entry = mEntries.mBuffer[i];
        if (!entry.link.hasProcInCalcState()) {
            entry.addFlags(link, flags);
            return true;
        }
    }
    return false;
}

// NON_MATCHING: address of Entry::is_new
bool NoticedActorLinks::removeFlags(const ksys::act::BaseProcLink& link, u16 flags) {
    for (s32 i = 0; i < mEntries.size(); ++i) {
        auto& entry = mEntries.mBuffer[i];
        if (entry.link == link && (entry.flags & flags)) {
            entry.removeFlags(flags);
            return true;
        }
    }
    return false;
}

bool NoticedActorLinks::hasLinkWithFlags(const ksys::act::BaseProcLink& link, u16 flags,
                                         bool ignore_new) {
    if (ignore_new) {
        for (auto& entry : mEntries) {
            if (!entry.is_new && entry.link == link && entry.hasFlags(flags))
                return true;
        }
        return false;
    }

    for (auto& entry : mEntries) {
        if (entry.link == link && entry.hasFlags(flags))
            return true;
    }
    return false;
}

void NoticedActorLinks::removeFlagsFromAll(u16 flags) {
    for (auto& entry : mEntries)
        entry.removeFlags(flags);
}

bool NoticedActorLinks::hasNoLinkWithFlags(u16 flags) {
    for (auto& entry : mEntries) {
        if (entry.link.hasProcInCalcState() && entry.hasFlags(flags))
            return false;
    }
    return true;
}

void NoticedActorLinks::update() {
    for (auto it = mEntries.begin(), end = mEntries.end(); it != end; ++it) {
        it->is_new = false;

        if (it->link.hasProcInCalcState() && (it->flags & 0x6e)) {
            const f32 lost_distance =
                mActor->getParam()->getRes().mGParamList->getEnemy()->mLostDist.ref();
            if (!isActorWithinDistance(mActor, &it->link, lost_distance))
                it->removeFlags(0x6e);
        }

        if (it->link.hasProcInCalcState() && (it->flags & 0x20)) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&it->link, &accessor);
            if (!accessor.checkFlagBit(25))
                it->removeFlags(0x20);
        }
    }
}

ksys::act::BaseProcLink* NoticedActorLinks::findNearestLink(u16 flags, const sead::Vector3f& pos) {
    ksys::act::BaseProcLink* nearest = nullptr;
    f32 min_distance_sq = sead::Mathf::maxNumber();
    for (auto it = mEntries.begin(), end = mEntries.end(); it != end; ++it) {
        auto& link = it->link;
        if (!link.hasProcInCalcState() || !it->hasFlags(flags))
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&link, &accessor);
        const auto link_pos = accessor.getActorMtx().getTranslation();
        const f32 distance_sq =
            sead::Mathf::square(pos.x - link_pos.x) + sead::Mathf::square(pos.z - link_pos.z);
        if (distance_sq < min_distance_sq) {
            min_distance_sq = distance_sq;
            nearest = &link;
        }
    }
    return nearest ? nearest : &ksys::act::getDummyBaseProcLink();
}

}  // namespace uking::act
