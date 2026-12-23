#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::action {

class PlayerDestinationTurnStarter : public PlayerAction {
    SEAD_RTTI_OVERRIDE(PlayerDestinationTurnStarter, PlayerAction)
public:
    explicit PlayerDestinationTurnStarter(const InitArg& arg);
    ~PlayerDestinationTurnStarter() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual void updateAnimation();
    virtual bool isAnimFinished() { return true; }
    virtual bool usesPartBind() { return true; }

    act::AngleIdx mYaw;
    ksys::act::BaseProcLink _28;
};

}  // namespace uking::action
