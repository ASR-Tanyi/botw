#pragma once

#include "Game/Actor/Action/actionTurnBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

class OnCliffTurn : public TurnBase {
    SEAD_RTTI_OVERRIDE(OnCliffTurn, TurnBase)
public:
    explicit OnCliffTurn(const InitArg& arg);
    ~OnCliffTurn() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void applyPosReduceRatio(f32 ratio) override;
    void getUpDir(sead::Vector3f* dir) override;
    void getFrontDir(sead::Vector3f* dir) override;
    void adjustTargetDir(sead::Vector3f* dir) override;

    // static_param at offset 0x90
    sead::SafeString mASName_s{};
    ksys::phys::CharacterState mPrevState;
};

}  // namespace uking::action
