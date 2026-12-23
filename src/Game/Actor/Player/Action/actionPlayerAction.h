#pragma once

#include "Game/Actor/Action/actionActionEx.h"
#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class PlayerAction : public ActionEx {
    SEAD_RTTI_OVERRIDE(PlayerAction, ActionEx)
public:
    explicit PlayerAction(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;

protected:
    void calc_() override;
    virtual bool checkASFinishedOrHoldEvent();

    act::Player* getPlayer() const { return static_cast<act::Player*>(mActor); }

    bool mIsChangeable = false;
};

}  // namespace uking::action
