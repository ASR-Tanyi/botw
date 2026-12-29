#pragma once

#include <basis/seadTypes.h>

namespace ksys::act {

class Actor;

/// Manages the NPCs that keep on moving around even when they are far away from the player.
// TODO: incomplete
class VillagerMgr {
public:
    virtual ~VillagerMgr();

    // 0x0000007100d5f80c
    void x_4(Actor* actor, s32 reason);
};

}  // namespace ksys::act
