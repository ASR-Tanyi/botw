#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/Awareness/actAITerror.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace ksys::act {

// NON_MATCHING: the stores to mLevels are not merged in the original
void AwarenessSource::reset() {
    mLevels[0] = 1.0;
    mLevels[3] = 1.0;
    mLevels[1] = 0.0;
    mLevels[2] = 0.0;
    _3c = 0;
    _40 = 0;
    mFlags = 0;
    _4c = -1.0;
}

bool AwarenessSource::checkFlag(s32 bit) {
    return mFlags.isOn(1 << bit);
}

const sead::BitFlag16* AwarenessSource::getFlags() {
    return &mFlags;
}

void AwarenessSource::setFlag(s32 bit, bool on) {
    mFlags.change(1 << bit, on);
}

bool AwarenessSource::getPos(sead::Vector3f* pos) {
    ActorLinkConstDataAccess accessor;
    if (!acquireActor(&mActorLink, &accessor))
        return false;
    pos->e = accessor.getPreviousPos().e;
    return true;
}

bool AwarenessSource::getVelocity(sead::Vector3f* velocity) {
    ActorLinkConstDataAccess accessor;
    if (!acquireActor(&mActorLink, &accessor))
        return false;
    velocity->e = accessor.getVelocity().e;
    return true;
}

void AwarenessSource::requestLevel(s32 type, f32 level) {
    if (type == 1 || type == 2) {
        if (mLevels[type] < level)
            mLevels[type] = level;
    } else {
        mLevels[type] = level;
    }
}

void AwarenessSource::setLevel(s32 type, f32 level) {
    mLevels[type] = level;
}

bool AwarenessSource::isSameActor(AwarenessSourceBase* other) {
    auto* source = sead::DynamicCast<AwarenessSource>(other);
    return source && mActorLink == source->mActorLink;
}

void AwarenessSourceHolder::addTerror(AITerror* terror) {
    if (AITerror* last = mFirstTerror) {
        while (last->mLinks.next)
            last = last->mLinks.next;
        terror->registerTo(this, last);
        return;
    }

    if (terror->registerTo(this, nullptr))
        mFirstTerror = terror;
}

void AwarenessSourceHolder::removeTerror(AITerror* terror) {
    if (mFirstTerror && mFirstTerror == terror)
        mFirstTerror = terror->mLinks.next;
    terror->unregister();
}

}  // namespace ksys::act
