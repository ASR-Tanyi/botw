#include "Game/Actor/actActorAtk.h"
#include "Game/Actor/Damage/actTgtHitFilter.h"
#include "Game/Actor/actSensorUserTag.h"

namespace uking::act {

ActorAtk::ActorAtk(ksys::act::Actor* actor) : ActorAtkBase(actor) {}

bool ActorAtk::resetHits() {
    if (mAttackHits)
        mAttackHits->reset();
    if (mSensorAttackHits)
        mSensorAttackHits->reset();
    return true;
}

void ActorAtk::resetHits2() {
    if (mAttackHits)
        mAttackHits->reset();
    if (mSensorAttackHits)
        mSensorAttackHits->reset();
}

s32 ActorAtk::getNumAttackInfo() const {
    return mAttackHits ? mAttackHits->num : 0;
}

s32 ActorAtk::getNumSensorAttackInfo() const {
    return mSensorAttackHits ? mSensorAttackHits->num : 0;
}

void ActorAtk::copyAttackInfosFrom(ActorAtk& other) {
    if (mAttackHits && other.mAttackHits)
        mAttackHits->assign(*other.mAttackHits);
}

void ActorAtk::addTgtHitFilter(TgtHitFilter* filter) {
    if (mTgtSensor)
        mTgtSensor->addHitFilter(filter);
}

void ActorAtk::removeTgtHitFilter(TgtHitFilter* filter) {
    if (mTgtSensor)
        mTgtSensor->removeHitFilter(filter);
}

}  // namespace uking::act
