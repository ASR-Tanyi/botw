#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actActor.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace uking::act {

// TODO
class PlayerBase : public ksys::act::Actor {
public:
    // FIXME: name for x and name+type for y
    void switchEquipment(const sead::SafeString& slot, int frames, int x = -1,
                         const uintptr_t& y = {});

    // FIXME: name for x
    void setExtraLife(s32 extra_life, f32 x);

    static bool isSlowStartInterval(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isGroundForEvent(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isDead(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isDamageOrDeathActionActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isSlowTimeActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool setPlayerStateToUnequipAndWait(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool reserveParashawlStart(const ksys::act::ActorLinkConstDataAccess& accessor);
};

}  // namespace uking::act
