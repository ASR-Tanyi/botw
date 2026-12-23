#include "Game/Actor/Behavior/behaviorSetThroughCloseWeapon.h"

namespace uking::behavior {

SetThroughCloseWeapon::SetThroughCloseWeapon(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

SetThroughCloseWeapon::~SetThroughCloseWeapon() = default;

bool SetThroughCloseWeapon::init_(sead::Heap* heap) {
    return true;
}

void SetThroughCloseWeapon::enter() {
    uking::act::addTgtHitFilter(mActor, &mHitFilter);
}

void SetThroughCloseWeapon::calc() {}

void SetThroughCloseWeapon::leave() {
    uking::act::removeTgtHitFilter(mActor, &mHitFilter);
}

void SetThroughCloseWeapon::loadParams() {}

bool SetThroughCloseWeapon::HitFilter::shouldIgnoreHit(void* a1, void* a2, void* a3, void* a4,
                                                       void* a5, void* a6,
                                                       const HitInfoMaybe& info) {
    return (info.type_flags & 7) != 0;
}

}  // namespace uking::behavior
