#pragma once

#include <container/seadBuffer.h>
#include "Game/Actor/actEnemy.h"

namespace uking::act {

// TODO: incomplete
class Swarm : public Enemy {
    SEAD_RTTI_OVERRIDE(Swarm, Enemy)
public:
    /// How the actors of the swarm move around their center.
    struct Pattern {
        f32 speed;
        f32 noise;
        s32 _8;
        s32 type;
    };

    struct Body {
        /* 0x00 */ u8 _0[0x20];
        /* 0x20 */ ksys::phys::RigidBody* body;
    };

    Pattern& getPattern() { return mPattern; }

    /// @return the index of the member of the swarm that the body belongs to (or -1).
    s32 findBody(const ksys::phys::RigidBody* body) const {
        for (s32 i = 0; i < mBodies.size(); ++i) {
            if (mBodies[i].body == body)
                return i;
        }
        return -1;
    }

private:
    /* 0x14c8 */ u8 _14c8[0x15f8 - 0x14c8];
    /* 0x15f8 */ sead::Buffer<Body> mBodies;
    /* 0x1608 */ u8 _1608[0x1620 - 0x1608];
    /* 0x1620 */ Pattern mPattern;
};

}  // namespace uking::act
