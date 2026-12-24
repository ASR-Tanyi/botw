#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::act {

/// Keeps track of a path search on the nav mesh.
// TODO: incomplete
struct NavSearchControl {
    enum class State {
        None = -1,
        Requested = 0,
        Found = 1,
        PartiallyFound = 2,
        Reached = 3,
    };

    void sub_7100710F04();
    void reset();
    void update();

    void requestPath(const sead::Vector3f& goal) {
        if (character) {
            character->requestPath(goal);
            state = State::Requested;
        }
    }

    void clearPath() {
        if (character)
            character->clearPath();
    }

    bool get1a0(sead::Vector3f* pos) const {
        if (!character || (state != State::Found && state != State::Reached))
            return false;
        *pos = character->get1a0();
        return true;
    }

    bool get1ac(sead::Vector3f* pos) const {
        if (!character || (state != State::Found && state != State::Reached))
            return false;
        *pos = character->get1ac();
        return true;
    }

    bool getGoal(sead::Vector3f* goal) const {
        if (!character || state == State::None)
            return false;
        *goal = character->getGoalLocked();
        return true;
    }

    void useCharacterRadius() {
        if (character)
            character->setPathRadius(character->getRadius());
    }

    void setPathRadius(f32 radius) {
        if (character)
            character->setPathRadius(radius);
    }

    ksys::phys::NavMeshCharacter* character;
    State state;
    s32 _c;
    sead::Vector3f _10;
};

}  // namespace uking::act
