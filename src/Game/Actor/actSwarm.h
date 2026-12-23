#pragma once

#include <basis/seadTypes.h>

namespace uking::act {

// TODO: incomplete
class Swarm {
public:
    /// How the actors of the swarm move around their center.
    struct Pattern {
        f32 speed;
        f32 noise;
        s32 _8;
        s32 type;
    };

    Pattern& getPattern() { return mPattern; }

private:
    u8 _0[0x1620];
    Pattern mPattern;
};

}  // namespace uking::act
