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

    void setAttackerMaybe(ksys::act::Actor* attacker);
    void setOwner(ksys::act::Actor* owner);

private:
    /* 0xb90 */ ksys::act::BaseProcLink mAttackerMaybe;
    /* 0xba0 */ ksys::act::BaseProcLink mOwner;
    /* 0xbb0 */ u8 _bb0[0xcf4 - 0xbb0];
    /* 0xcf4 */ sead::BitFlag8 _cf4;
};

}  // namespace uking::act
