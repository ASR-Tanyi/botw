#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class LynelStandBody : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(LynelStandBody, ksys::act::ai::Behavior)
public:
    explicit LynelStandBody(const InitArg& arg);
    ~LynelStandBody() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const f32* mStandRatioFB_s{};
    const f32* mStandRatioLR_s{};
    void* mLynelBodyControlUnit_a{};
};
KSYS_CHECK_SIZE_NX150(LynelStandBody, 0x40);

}  // namespace uking::behavior
