#include "Game/Actor/actActorContactCollector.h"

namespace uking::act {

void ActorContactCollector::reset() {
    if (mSteepContacts)
        mSteepContacts->clear();
    if (mOnGroundContacts)
        mOnGroundContacts->clear();
    if (mBodyHits)
        mBodyHits->clear();
}

bool ActorContactCollector::clearBodyHitsAndReturnTrue() {
    if (mBodyHits)
        mBodyHits->clear();
    return true;
}

void ActorContactCollector::clearBodyHits() {
    if (mBodyHits)
        mBodyHits->clear();
}

bool ActorContactCollector::hasSteepContacts() const {
    return mSteepContacts && mSteepContacts->getNum() > 0;
}

s32 ActorContactCollector::getNumSteepContacts() const {
    return mSteepContacts ? mSteepContacts->getNum() : 0;
}

bool ActorContactCollector::hasOnGroundContacts() const {
    return mOnGroundContacts && mOnGroundContacts->getNum() > 0;
}

s32 ActorContactCollector::getNumOnGroundContacts() const {
    return mOnGroundContacts ? mOnGroundContacts->getNum() : 0;
}

bool ActorContactCollector::hasBodyHits() const {
    return mBodyHits && mBodyHits->num > 0;
}

s32 ActorContactCollector::getNumBodyHits() const {
    return mBodyHits ? mBodyHits->num : 0;
}

bool ActorContactCollector::hasBodyHitCollision() const {
    return mBodyHits && mBodyHits->has_collision;
}

GroundContact* ActorContactCollector::getSteepContact(s32 idx) const {
    return mSteepContacts ? &mSteepContacts->get(idx) : nullptr;
}

GroundContact* ActorContactCollector::getOnGroundContact(s32 idx) const {
    return mOnGroundContacts ? &mOnGroundContacts->get(idx) : nullptr;
}

BodyHit* ActorContactCollector::getBodyHit(s32 idx) const {
    return mBodyHits ? &mBodyHits->hits[idx] : nullptr;
}

}  // namespace uking::act
