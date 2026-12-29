#include "Game/Actor/Action/actionAreaActorObserveByGroup.h"
#include "Game/Actor/actBullet.h"
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

AreaActorObserveByGroup::AreaActorObserveByGroup(const InitArg& arg) : AreaActorObserve(arg) {}

AreaActorObserveByGroup::~AreaActorObserveByGroup() = default;

bool AreaActorObserveByGroup::init_(sead::Heap* heap) {
    mFilters[0].bind(this, &AreaActorObserveByGroup::isArrow);
    mFilters[1].bind(this, &AreaActorObserveByGroup::isWeapon);
    mFilters[2].bind(this, &AreaActorObserveByGroup::isStruckByLightning);
    mFilters[3].bind(this, &AreaActorObserveByGroup::isIdleRideableAnimal);
    mFilters[4].bind(this, &AreaActorObserveByGroup::isShotArrow);
    mActorGroup = *mActorGroupForObserveTag_m;
    return AreaActorObserve::init_(heap);
}

void AreaActorObserveByGroup::applyParams() {
    if (*mActorGroupForObserveTag_m != mActorGroup)
        mActorGroup = *mActorGroupForObserveTag_m;
}

bool AreaActorObserveByGroup::isArrow(const ksys::act::ActorLinkConstDataAccess& accessor) {
    return accessor.hasTag(ksys::act::tags::Arrow);
}

bool AreaActorObserveByGroup::isWeapon(const ksys::act::ActorLinkConstDataAccess& accessor) {
    return accessor.isWeaponProfile();
}

bool AreaActorObserveByGroup::isStruckByLightning(
    const ksys::act::ActorLinkConstDataAccess& accessor) {
    return ksys::act::isStruckByLightning(accessor);
}

bool AreaActorObserveByGroup::isIdleRideableAnimal(
    const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* rideable = accessor.getRideable();
    if (!rideable)
        return false;

    const auto& link = rideable->getProcLink();
    switch (link.getRiddenAnimalType().value) {
    case 1:
    case 3:
    case 4:
    case 6:
        break;
    default:
        return false;
    }
    return link.getC() == 1 && !link.isActiveHorse();
}

bool AreaActorObserveByGroup::isShotArrow(const ksys::act::ActorLinkConstDataAccess& accessor) {
    ksys::act::ActorLinkConstDataAccess arrow;
    arrow.acquireActor(accessor);
    return !act::Bullet::isHold(arrow) && act::Bullet::isFittingOrShootingArrow(arrow);
}

void AreaActorObserveByGroup::loadMapUnitParams() {
    getMapUnitParam(&mActorGroupForObserveTag_m, "ActorGroupForObserveTag");
}

bool AreaActorObserveByGroup::isObserveTarget(const ksys::act::ActorLinkConstDataAccess& accessor) {
    if (u32(mActorGroup) >= u32(mFilters.size()))
        return false;
    return mFilters[mActorGroup](accessor);
}

bool AreaActorObserveByGroup::shouldIgnoreBody(ksys::phys::RigidBody* body) {
    if (body && mActorGroup == s32(Group::ShotArrow)) {
        const sead::SafeString name = body->getHkBodyName();
        if (name != "SensorForArea")
            return true;
    }
    return AreaActorObserve::shouldIgnoreBody(body);
}

}  // namespace uking::action
