#pragma once

#include "Game/Actor/actDynamicActor.h"

namespace uking::act {

/// Arrows, rocks and other things that are shot by an actor.
// TODO: incomplete
class Bullet : public DynamicActor {
    SEAD_RTTI_OVERRIDE(Bullet, DynamicActor)
public:
    explicit Bullet(const CreateArg& arg);
    ~Bullet() override;

    static bool isHoldByOwner(const ksys::act::ActorLinkConstDataAccess& accessor,
                              const ksys::act::ActorLinkConstDataAccess& owner);
    static bool isHold(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isFittingOrShootingArrow(const ksys::act::ActorLinkConstDataAccess& accessor);

    bool shouldKeepOnShooterDeleteMaybe() const { return _cf4.isOn(0x10); }

private:
    /* 0xb90 */ u8 _b90[0xcf4 - 0xb90];
    /* 0xcf4 */ sead::BitFlag8 _cf4;
};

}  // namespace uking::act
