#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class DieSelect : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(DieSelect, ksys::act::ai::Ai)
public:
    explicit DieSelect(const InitArg& arg);
    ~DieSelect() override;

    bool isChangeable() const override { return false; }
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
protected:
    /// @param attack_type,damage_type -1 if the actor has no damage manager.
    virtual void changeToDieState(s32 attack_type, s32 damage_type, bool a3, bool is_sneak_attack);
    virtual void prepareDrop() {}
    bool isWetDeath(s32 attack_type, s32 damage_type) const;
};

}  // namespace uking::ai
