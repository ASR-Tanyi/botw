#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::action {

class PlayerClimbRest : public PlayerAction {
    SEAD_RTTI_OVERRIDE(PlayerClimbRest, PlayerAction)
public:
    explicit PlayerClimbRest(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool isChangeable() const override { return false; }

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    // static_param at offset 0x20
    const float* mEnergyClimb_s{};
    ksys::act::BaseProcLink _28;
};

}  // namespace uking::action
