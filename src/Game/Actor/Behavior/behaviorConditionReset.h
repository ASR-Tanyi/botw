#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class ConditionReset : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(ConditionReset, ksys::act::ai::Behavior)
public:
    explicit ConditionReset(const InitArg& arg);
    ~ConditionReset() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void onChangeChild() override;
    void loadParams() override;

protected:
    const bool* mIsResetBurn_s{};
    const bool* mIsResetIce_s{};
    const bool* mIsResetElectric_s{};
};
KSYS_CHECK_SIZE_NX150(ConditionReset, 0x40);

}  // namespace uking::behavior
