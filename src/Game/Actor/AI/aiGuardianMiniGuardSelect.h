#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class GuardianMiniGuardSelect : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(GuardianMiniGuardSelect, ksys::act::ai::Ai)
public:
    explicit GuardianMiniGuardSelect(const InitArg& arg);
    ~GuardianMiniGuardSelect() override;

    bool isFailed() const override { return getCurrentChild()->isFailed(); }
    bool isFinished() const override { return getCurrentChild()->isFinished(); }
    bool isChangeable() const override { return getCurrentChild()->isChangeable(); }
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    const int* mASSlotRight_s{};
    // static_param at offset 0x40
    const int* mASSlotLeft_s{};
    // static_param at offset 0x48
    const int* mASSlotBack_s{};
};

}  // namespace uking::ai
