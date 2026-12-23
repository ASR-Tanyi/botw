#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class PlayerEventStartWait : public PlayerAction {
    SEAD_RTTI_OVERRIDE(PlayerEventStartWait, PlayerAction)
public:
    explicit PlayerEventStartWait(const InitArg& arg);
    ~PlayerEventStartWait() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    bool isChangeable() const override { return mIsChangeable; }

protected:
    void calc_() override;

    f32 _20 = 0;
};

}  // namespace uking::action
