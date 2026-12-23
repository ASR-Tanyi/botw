#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class ChangeEnableNearTrigger : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(ChangeEnableNearTrigger, ksys::act::ai::Behavior)
public:
    explicit ChangeEnableNearTrigger(const InitArg& arg);
    ~ChangeEnableNearTrigger() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const bool* mEnable_s{};
    const bool* mIsRestoreWhenLeave_s{};
    bool _38{};
};
KSYS_CHECK_SIZE_NX150(ChangeEnableNearTrigger, 0x40);

}  // namespace uking::behavior
