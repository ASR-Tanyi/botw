#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class PlayerTurnInner : public PlayerAction {
    SEAD_RTTI_OVERRIDE(PlayerTurnInner, PlayerAction)
public:
    explicit PlayerTurnInner(const InitArg& arg);
    ~PlayerTurnInner() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool isChangeable() const override { return false; }

protected:
    void calc_() override;

    sead::Vector3f _20 = sead::Vector3f::zero;
};

}  // namespace uking::action
