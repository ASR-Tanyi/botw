#pragma once

#include "Game/Actor/Area/Action/actionAreaActorObserve.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class AreaObserveActorAction : public AreaActorObserve {
    SEAD_RTTI_OVERRIDE(AreaObserveActorAction, AreaActorObserve)
public:
    explicit AreaObserveActorAction(const InitArg& arg);
    ~AreaObserveActorAction() override;

    void applyParams() override;

    void loadMapUnitParams() override;
    bool isObserveTarget(const ksys::act::ActorLinkConstDataAccess& accessor) override;

protected:
    // map_unit_param at offset 0x60
    sead::SafeString mActorName_m{};
    // map_unit_param at offset 0x70
    sead::SafeString mTargetUniqueName_m{};
    // map_unit_param at offset 0x80
    const bool* mForceCalcInEvent_m{};
    // map_unit_param at offset 0x88
    const int* mIsMagneGrabbed_m{};
    // map_unit_param at offset 0x90
    const int* mIsStopFromStopTimer_m{};
};

}  // namespace uking::action
