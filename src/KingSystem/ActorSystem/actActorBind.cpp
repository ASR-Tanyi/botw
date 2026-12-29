#include "KingSystem/ActorSystem/actActorBind.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace ksys::act {

ActorBind::ActorBind() = default;

Actor* ActorBind::getActor(BaseProc* other_proc) {
    if (mOtherProc)
        other_proc = mOtherProc;

    auto* actor = sead::DynamicCast<Actor>(mLink.getProc(nullptr, other_proc));
    if (actor && actor->get738().hasProc()) {
        auto& link = actor->get738();
        {
            ActorLinkConstDataAccess accessor;
            acquireActor(&link, &accessor);
            if (accessor.isStateCalc()) {
                mLink = link;
                actor = sead::DynamicCast<Actor>(mLink.getProc(nullptr, other_proc));
            }
        }
    }

    if (actor && actor->isCalc() && actor->getSpecialJobTypesMaskOverride().isOn(2))
        return actor;
    return nullptr;
}

gsys::Model* ActorBind::getModel(BaseProc* other_proc) {
    auto* actor = getActor(other_proc);
    if (!actor)
        return nullptr;
    return actor->getModel();
}

/// @return whether the actor has physics.
static bool getPhysicsFlag(bool* on, Actor* actor, phys::InstanceSet::Flag flag) {
    if (!actor || !actor->getPhysics())
        return false;
    *on = actor->getPhysics()->isFlagOn(flag);
    return true;
}

bool ActorBind::m6(Actor* actor) {
    bool on;
    const bool has_physics = getPhysicsFlag(&on, getActor(actor), phys::InstanceSet::Flag::_8);
    return on && has_physics;
}

bool ActorBind::m7(Actor* actor) {
    bool on;
    const bool has_physics = getPhysicsFlag(&on, getActor(actor), phys::InstanceSet::Flag::_10);
    return on && has_physics;
}

bool ActorBind::m8(Actor* actor) {
    bool on;
    const bool has_physics =
        getPhysicsFlag(&on, getActor(actor), phys::InstanceSet::Flag::DisableDraw);
    return on && has_physics;
}

void ActorBind::m9(Actor* actor) {
    auto* bound_actor = getActor(actor);
    if (!bound_actor)
        return;

    if (bound_actor->getPhysics() && actor->getPhysics())
        actor->getPhysics()->sub_7100FB9BAC(bound_actor->getPhysics());
}

}  // namespace ksys::act
