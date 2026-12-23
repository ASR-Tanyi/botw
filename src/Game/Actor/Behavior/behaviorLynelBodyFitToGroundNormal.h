#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class LynelBodyFitToGroundNormal : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(LynelBodyFitToGroundNormal, ksys::act::ai::Behavior)
public:
    explicit LynelBodyFitToGroundNormal(const InitArg& arg);
    ~LynelBodyFitToGroundNormal() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const f32* mCorrectAngleMax_s{};
    void* mLynelBodyControlUnit_a{};
};
KSYS_CHECK_SIZE_NX150(LynelBodyFitToGroundNormal, 0x38);

}  // namespace uking::behavior
