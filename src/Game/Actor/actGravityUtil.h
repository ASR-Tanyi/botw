#pragma once

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::act {

/// Returns the direction opposite to the gravity, or the Y axis if there is no gravity.
inline void getActorUpDir(sead::Vector3f* up, ksys::act::Actor* actor) {
    getActorGravity(up, actor);
    sead::Vector3f dir = -*up;
    if (dir.normalize() < sead::Mathf::epsilon())
        dir.set(sead::Vector3f::ey);
    up->set(dir);
}

/// Projects the front direction of an actor onto the plane that is perpendicular to the gravity.
inline void getActorFrontOnGravityPlane(sead::Vector3f* dir, ksys::act::Actor* actor) {
    sead::Vector3f up;
    sead::Vector3f front;
    actor->getMtx().getBase(front, 2);
    getActorUpDir(&up, actor);
    ksys::util::projectOnPlane(&front, front, up);
    front.normalize();
    *dir = front;
}

}  // namespace uking::act
