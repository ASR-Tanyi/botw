#include "KingSystem/Game/gameSpeakerInfo.h"
#include <thread/seadCriticalSection.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace ksys::game {

SpeakerInfo::SpeakerInfo() {
    mHeadPosition.set(0, 0, 0);
    mPosition.set(0, 0, 0);
}

void SpeakerInfo::updatePosition() {
    if (!mLink.hasProc())
        return;

    act::ActorLinkConstDataAccess accessor;
    act::acquireActor(&mLink, &accessor);
    mHeadPosition = accessor.getPreviousPos2();
    accessor.getActorMtx().getTranslation(mPosition);
}

void SpeakerInfo::reset() {
    mCS.lock();
    mLink.reset();
    mCS.unlock();
}

bool SpeakerInfo::isSpeaker(act::Actor* actor) const {
    return mLink.hasProc() && mLink.hasProcById(actor);
}

bool SpeakerInfo::setSpeaker(act::Actor* actor) {
    reset();
    if (!actor)
        return true;

    mCS.lock();
    const bool acquired = mLink.acquire(actor, false);
    if (acquired)
        updatePosition();
    mCS.unlock();
    return acquired;
}

bool SpeakerInfo::getHeadPosition(sead::Vector3f* pos) const {
    if (!mLink.hasProc())
        return false;
    if (pos)
        *pos = mHeadPosition;
    return true;
}

bool SpeakerInfo::getPosition(sead::Vector3f* pos) const {
    if (!mLink.hasProc())
        return false;
    if (pos)
        *pos = mPosition;
    return true;
}

}  // namespace ksys::game
