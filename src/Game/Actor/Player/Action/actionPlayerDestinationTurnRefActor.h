#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::action {

class PlayerDestinationTurnRefActor : public PlayerAction {
    SEAD_RTTI_OVERRIDE(PlayerDestinationTurnRefActor, PlayerAction)
public:
    explicit PlayerDestinationTurnRefActor(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool isChangeable() const override { return false; }

protected:
    void calc_() override;
    virtual void updateAnimation();
    virtual bool isAnimFinished() { return true; }
    virtual bool usesPartBind() { return true; }

    // dynamic_param at offset 0x20
    sead::SafeString mUniqName_d{};
    act::AngleIdx mYaw;
    ksys::act::BaseProcLink _38;
    ksys::act::BaseProcLink _48;
    s32 _58 = 0;
};

}  // namespace uking::action
