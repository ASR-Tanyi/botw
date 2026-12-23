#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class PlayerHorseGetOffInDemo : public PlayerAction {
    SEAD_RTTI_OVERRIDE(PlayerHorseGetOffInDemo, PlayerAction)
public:
    explicit PlayerHorseGetOffInDemo(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    bool isChangeable() const override { return false; }

protected:
    void calc_() override;

    s32 _20 = 0;
};

}  // namespace uking::action
