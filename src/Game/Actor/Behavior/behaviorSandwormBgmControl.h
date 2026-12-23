#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SandwormBgmControl : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SandwormBgmControl, ksys::act::ai::Behavior)
public:
    explicit SandwormBgmControl(const InitArg& arg);
    ~SandwormBgmControl() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void loadParams() override;

protected:
    const s32* mType_s{};
    const bool* mIsEnable_s{};
};
KSYS_CHECK_SIZE_NX150(SandwormBgmControl, 0x38);

}  // namespace uking::behavior
