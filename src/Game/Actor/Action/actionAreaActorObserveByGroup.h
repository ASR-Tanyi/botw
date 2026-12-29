#pragma once

#include "Game/Actor/Area/Action/actionAreaActorObserve.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class AreaActorObserveByGroup : public AreaActorObserve {
    SEAD_RTTI_OVERRIDE(AreaActorObserveByGroup, AreaActorObserve)
public:
    explicit AreaActorObserveByGroup(const InitArg& arg);
    ~AreaActorObserveByGroup() override;

    bool init_(sead::Heap* heap) override;
    void applyParams() override;
    void loadMapUnitParams() override;

    bool isObserveTarget(const ksys::act::ActorLinkConstDataAccess& accessor) override;
    bool shouldIgnoreBody(ksys::phys::RigidBody* body) override;

protected:
    enum class Group {
        Arrow = 0,
        Weapon = 1,
        StruckByLightning = 2,
        RideableAnimal = 3,
        ShotArrow = 4,
    };

    using Filter =
        sead::Delegate1R<AreaActorObserveByGroup, const ksys::act::ActorLinkConstDataAccess&, bool>;

    bool isArrow(const ksys::act::ActorLinkConstDataAccess& accessor);
    bool isWeapon(const ksys::act::ActorLinkConstDataAccess& accessor);
    bool isStruckByLightning(const ksys::act::ActorLinkConstDataAccess& accessor);
    bool isIdleRideableAnimal(const ksys::act::ActorLinkConstDataAccess& accessor);
    bool isShotArrow(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Indexed by Group.
    sead::SafeArray<Filter, 5> mFilters;
    s32 mActorGroup{};
    // map_unit_param at offset 0x108
    const s32* mActorGroupForObserveTag_m{};
};

}  // namespace uking::action
