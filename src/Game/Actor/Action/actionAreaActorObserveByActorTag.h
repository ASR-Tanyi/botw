#pragma once

#include "Game/Actor/Area/Action/actionAreaActorObserve.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class AreaActorObserveByActorTag : public AreaActorObserve {
    SEAD_RTTI_OVERRIDE(AreaActorObserveByActorTag, AreaActorObserve)
public:
    explicit AreaActorObserveByActorTag(const InitArg& arg);
    ~AreaActorObserveByActorTag() override;

    bool init_(sead::Heap* heap) override;

    void applyParams() override;

    void loadMapUnitParams() override;
    bool isObserveTarget(const ksys::act::ActorLinkConstDataAccess& accessor) override;

protected:
    void updateActorTagHash();

    u32 mActorTagHash{};
    // map_unit_param at offset 0x68
    sead::SafeString mActorTag_m{};
};

}  // namespace uking::action
