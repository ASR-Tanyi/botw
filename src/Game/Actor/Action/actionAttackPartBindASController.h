#pragma once

#include "Game/Actor/Action/actionAttackASController.h"

namespace uking::action {

/// Attacks with a weapon that is specified by a dynamic parameter.
class AttackPartBindASController : public AttackASController {
    SEAD_RTTI_OVERRIDE(AttackPartBindASController, AttackASController)
public:
    explicit AttackPartBindASController(ksys::act::ai::ActionBase* action);

    void enter(ksys::act::ai::InlineParamPack* params) override;

    void setASSlot(s32 slot) { mASSlot = slot; }

protected:
    void loadWeaponIdxParam() override;
    s32 getASSlot() override { return mASSlot; }
    bool checkAttackStartASEvent(ksys::as::ASEventInfo* info) override;
    bool checkAttackEndASEvent() override;

    s32 mASSlot = 0;
};
KSYS_CHECK_SIZE_NX150(AttackPartBindASController, 0x90);

}  // namespace uking::action
