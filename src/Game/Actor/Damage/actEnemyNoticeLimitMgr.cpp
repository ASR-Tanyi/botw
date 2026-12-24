#include "Game/Actor/Damage/actEnemyNoticeLimitMgr.h"
#include <mutex>
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::act {

// NON_MATCHING: different order of the branches; the original has no null check for the actor
void EnemyNoticeLimitMgr::update() {
    if (mAttackIntervalTimer.value > 0.0f)
        mAttackIntervalTimer.update();

    const sead::Vector3f player_pos = getPlayerPosition();
    for (s32 i = 0; i < mEntries.size(); ++i) {
        if (mEntries[i].link.hasProc()) {
            auto* actor =
                sead::DynamicCast<ksys::act::Actor>(mEntries[i].link.getProc(nullptr, nullptr));
            const sead::Vector3f pos = actor->getMtx().getTranslation();
            mEntries[i].distance = (pos - player_pos).length();
            mEntries[i].is_visible = ksys::act::isPosInCameraFrustum(pos);
        } else {
            for (s32 j = i; j < mEntries.size() - 1; ++j)
                mEntries[j] = mEntries[j + 1];
            mEntries[mEntries.size() - 1].link.reset();
        }
    }

    mNumActiveEntries = 0;
    for (s32 i = 0; i < mEntries.size(); ++i) {
        if (mEntries[i].link.hasProcInCalcState())
            ++mNumActiveEntries;
    }
}

bool EnemyNoticeLimitMgr::tryStartAttackInterval(ksys::act::Actor* actor, s32 interval) {
    if (mAttackIntervalTimer.value > 0.0f)
        return false;
    mAttackIntervalTimer.value = interval;
    return true;
}

bool EnemyNoticeLimitMgr::isAttackPermitted(ksys::act::Actor* actor) const {
    return mAttackIntervalTimer.value <= 0.0f;
}

// NON_MATCHING: the last loops are optimized differently
bool EnemyNoticeLimitMgr::tryAdd(const Entry& entry, s32 limit) {
    std::lock_guard<ksys::util::SpinLock> lock(mLock);

    for (s32 i = 0; i < mEntries.size(); ++i) {
        if (mEntries[i].link == entry.link)
            return true;
    }

    for (s32 i = 0; i < mEntries.size(); ++i) {
        if (mEntries[i].link.hasProc()) {
            const f32 margin = mEntries[i].is_visible ? 10.0f : 0.0f;
            if (entry.distance < mEntries[i].distance - margin) {
                for (s32 j = i; j < mEntries.size() - 1; ++j)
                    mEntries[j] = mEntries[j + 1];
                mEntries[mEntries.size() - 1].link.reset();
                break;
            }
            --limit;
        }
        if (limit < 1)
            return false;
    }

    for (s32 i = 0; i < mEntries.size(); ++i) {
        if (!mEntries[i].link.hasProc()) {
            mEntries[i] = entry;
            break;
        }
        if (mEntries[i].distance > entry.distance) {
            for (s32 j = mEntries.size() - 2; j >= i; --j)
                mEntries[j + 1] = mEntries[j];
            mEntries[i] = entry;
            break;
        }
    }
    return true;
}

bool EnemyNoticeLimitMgr::contains(ksys::act::Actor* actor) const {
    for (s32 i = 0; i < mEntries.size(); ++i) {
        if (mEntries[i].link.hasProcById(actor))
            return true;
    }
    return false;
}

bool EnemyNoticeLimitMgr::remove(ksys::act::Actor* actor) {
    std::lock_guard<ksys::util::SpinLock> lock(mLock);

    bool removed = false;
    for (s32 i = 0; i < mEntries.size(); ++i) {
        removed |= mEntries[i].link.hasProcById(actor);
        if (!removed)
            continue;
        if (i < mEntries.size() - 1)
            mEntries[i] = mEntries[i + 1];
        else
            mEntries[i].link.reset();
    }
    return removed;
}

bool EnemyNoticeLimitMgr::tryClaimSlot(ksys::act::Actor* actor) {
    std::lock_guard<ksys::util::SpinLock> lock(mSlotLock);

    if (mSlotOwnerId == -1) {
        mSlotOwnerId = actor->getId();
        return true;
    }
    return mSlotOwnerId == actor->getId();
}

void EnemyNoticeLimitMgr::releaseSlot(ksys::act::Actor* actor) {
    std::lock_guard<ksys::util::SpinLock> lock(mSlotLock);
    mSlotOwnerId = -1;
}

}  // namespace uking::act
