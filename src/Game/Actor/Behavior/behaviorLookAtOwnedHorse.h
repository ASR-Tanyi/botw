#pragma once

#include "Game/Actor/Behavior/behaviorInterestNeckControl.h"

namespace uking::behavior {

class LookAtOwnedHorse : public InterestNeckControl {
    SEAD_RTTI_OVERRIDE(LookAtOwnedHorse, InterestNeckControl)
public:
    explicit LookAtOwnedHorse(const InitArg& arg);
    ~LookAtOwnedHorse() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const f32* mDistance_s{};
    void* _60 = nullptr;
};
KSYS_CHECK_SIZE_NX150(LookAtOwnedHorse, 0x68);

}  // namespace uking::behavior
