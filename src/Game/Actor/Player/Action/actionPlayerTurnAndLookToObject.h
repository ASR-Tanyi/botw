#pragma once

#include <prim/seadSafeString.h>
#include "Game/Actor/Player/Action/actionPlayerLookAtObject.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::phys {
class CharacterController;
}

namespace uking::action {

class PlayerTurnAndLookToObject : public PlayerLookAtObject {
    SEAD_RTTI_OVERRIDE(PlayerTurnAndLookToObject, PlayerLookAtObject)
public:
    explicit PlayerTurnAndLookToObject(const InitArg& arg);
    ~PlayerTurnAndLookToObject() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool isChangeable() const override { return false; }

protected:
    void calc_() override;
    virtual void startTurn();
    virtual void updateTurn(ksys::phys::CharacterController* controller);

    // dynamic_param at offset 0xc8
    bool* mIsUseSlowTurn_d{};
    // dynamic_param at offset 0xd0
    bool* mIsTurnToLookAtPos_d{};
    bool _d8 = false;
    bool _d9 = false;
    sead::FixedSafeString<64> _e0{""};
};

}  // namespace uking::action
