#pragma once

#include "Game/Actor/AI/aiDieSelectChemicalPlus.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class DieSelectChemShockPlus : public DieSelectChemicalPlus {
    SEAD_RTTI_OVERRIDE(DieSelectChemShockPlus, DieSelectChemicalPlus)
public:
    explicit DieSelectChemShockPlus(const InitArg& arg);
    ~DieSelectChemShockPlus() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
protected:
    void changeToDieState(s32 attack_type, s32 damage_type, bool a3, bool is_sneak_attack) override;
};

}  // namespace uking::ai
