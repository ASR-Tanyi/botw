#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Action/actionChemicalAttack.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class ChemicalPhysBall : public ChemicalAttack {
    SEAD_RTTI_OVERRIDE(ChemicalPhysBall, ChemicalAttack)
public:
    explicit ChemicalPhysBall(const InitArg& arg);
    ~ChemicalPhysBall() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void updateMove() override;
    bool shouldDelete() override;
    virtual f32 getDeleteTime();

    // static_param at offset 0x90
    const int* mDeleteTime_s{};
    sead::Vector3f mPrevPos = sead::Vector3f::zero;
    f32 mMoveDistance{};
    ksys::Timer mTimer{0, 0};
    bool mHasDeleteTime{};
};

}  // namespace uking::action
